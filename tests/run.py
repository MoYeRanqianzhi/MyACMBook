from argparse import ArgumentParser
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import unicodedata


ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build/tests"
# 真题章节的每道题自成一个文件夹（题面讲解 .typ、参考程序 .cpp、测试 .test.cpp），
# 可以随时增删，所以和书中必需的 code/ 分开存放；检查规则与 code/ 和各章正文相同。
PROBLEMS = ROOT / "problems"
WARNINGS = ["-Wall", "-Wextra", "-Wno-sign-compare", "-Wno-unused-parameter",
            "-Wno-unused-const-variable"]
MODES = {"release": ["-O2"], "debug": ["-O0", "-g", "-D_GLIBCXX_DEBUG"]}
# Statements from editor snippets belong inside a function with its variables declared.
SYNTAX_CONTEXTS = {
    "fori": "void example(int n)",
    "fors": "void example(vector<int>& a)",
}


def relative(path):
    return path.relative_to(ROOT).as_posix()


def read(path):
    return path.read_text(encoding="utf-8")


# On Windows a MinGW program loads libstdc++-6.dll from PATH. When another toolchain's copy comes
# first (Git for Windows ships an older one), programs that need newer symbols die with
# STATUS_ENTRYPOINT_NOT_FOUND (0xC0000139). Put the directory of the g++ that built them first.
GXX_DIR = Path(shutil.which("g++") or "g++").resolve().parent
RUN_ENV = {**os.environ, "PATH": f"{GXX_DIR}{os.pathsep}{os.environ.get('PATH', '')}"}


def run(command, cwd, timeout=None):
    proc = subprocess.run(command, cwd=cwd, capture_output=True, encoding="utf-8",
                          errors="replace", timeout=timeout, env=RUN_ENV)
    output = " ".join((proc.stdout + "\n" + proc.stderr).split())
    if proc.returncode:
        raise ValueError(f"exit {proc.returncode}: {output}")
    return output


def compile_cpp(args):
    # g++ should emit no diagnostic output at all on a clean build.
    output = run(["g++", "-std=c++20", *args], ROOT)
    if output:
        raise ValueError(output)


def build_and_run(src, mode, timeout):
    # Separate build directories avoid collisions across modes and test suites;
    # the test's own path keeps problem folders apart from same-named code directories.
    out = BUILD / mode / src.parent.relative_to(ROOT)
    out.mkdir(parents=True, exist_ok=True)
    exe = out / (src.stem + (".exe" if os.name == "nt" else ""))
    compile_cpp([*MODES[mode], *WARNINGS, relative(src), "-o", relative(exe)])
    run([str(exe)], out, timeout)


def syntax_check(src):
    if src.stem in SYNTAX_CONTEXTS:
        wrapper = BUILD / f"{src.stem}.syntax.cpp"
        wrapper.write_text(f'#include "../../tests/prelude.h"\n'
                           f'{SYNTAX_CONTEXTS[src.stem]} {{\n'
                           f'#include "../../{relative(src)}"\n}}\n', encoding="utf-8")
        src = wrapper
    compile_cpp(["-fsyntax-only", relative(src)])


# 书只用 scripts/fetch-fonts.sh 下载到这里的字体编译，不读系统字体：
# 这样本地和 CI 排出的版面完全一样，主题里写错或漏下的字体会以 unknown font family 警告暴露出来。
FONTS = ROOT / "build/fonts"


def build_book():
    if not FONTS.is_dir():
        raise ValueError("build/fonts is missing; run: bash scripts/fetch-fonts.sh")
    output = run(["typst", "compile", "--root", ".", "--font-path", relative(FONTS),
                  "--ignore-system-fonts", "book/main.typ", "build/book.pdf"], ROOT)
    if output:
        raise ValueError(output)


def check_sources(sources, tests):
    issues = {name: [] for name in ("prelude", "coverage", "punctuation/links",
                                    "code-file paths")}
    acm = read(ROOT / "code/template/acm.cpp")
    head = re.match(r"\A#include <bits/stdc\+\+\.h>\n.*?^const int MOD = [^\n]+;\n",
                    acm, re.MULTILINE | re.DOTALL)
    if not head or head[0] != read(ROOT / "tests/prelude.h"):
        issues["prelude"].append("tests/prelude.h differs from the main template head")

    included = set()
    for src in tests:
        for path in re.findall(r'^\s*#\s*include\s*"([^"]+)"', read(src), re.MULTILINE):
            included.add((src.parent / path).resolve())
    untested = set()
    for n, line in enumerate(read(ROOT / "tests/untested.txt").splitlines(), 1):
        fields = line.split(maxsplit=1)
        if len(fields) != 2:
            issues["coverage"].append(f"tests/untested.txt:{n}: expected a path and reason")
            continue
        path = ROOT / fields[0]
        if path not in sources or path in untested:
            issues["coverage"].append(f"tests/untested.txt:{n}: invalid or repeated path")
        else:
            untested.add(path)
    issues["coverage"].extend(relative(src) for src in sorted(sources - included - untested))

    displayed = set()
    wide_lines = []
    chapters = set((ROOT / "book/chapters").glob("*.typ")) | set(PROBLEMS.rglob("*.typ"))
    for src in sorted(chapters | sources):
        text = read(src)
        fence = None
        for n, line in enumerate(text.splitlines(), 1):
            code = line if src in sources else None
            if src in chapters:
                # A longer fence lets the raw body contain shorter backtick runs.
                if fence is not None:
                    close = re.search(rf"(?<!`){fence}(?!`)", line)
                    code = line[:close.start()] if close else line
                    if close:
                        fence = None
                elif not line.lstrip().startswith("//"):
                    opening = re.search(r"(?<!`)(`{3,})[\w+.-]*\s*$", line)
                    if opening:
                        fence = opening[1]
            # Wide and full-width characters take two columns in the print convention.
            if code is not None:
                width = sum(4 if c == "\t" else 2 if unicodedata.east_asian_width(c) in "WF"
                            else 1 for c in code)
                if width > 88:
                    wide_lines.append(f"{relative(src)}:{n} ({width})")
            if re.search("[\u00b7\u2027\u30fb]", line) or (
                src in chapters and re.search(r"http|www\.", line, re.IGNORECASE)
            ):
                issues["punctuation/links"].append(f"{relative(src)}:{n}")
        if src in chapters:
            for match in re.finditer(r'\bcode-file\(\s*"([^"]+)"', text):
                path = match[1]
                target = (ROOT / path.lstrip("/") if path.startswith("/")
                          else src.parent / path).resolve()
                if not target.is_file():
                    issues["code-file paths"].append(f"{relative(src)}: {path}")
                displayed.add(target)

    for path in sorted(sources - displayed):
        print(f"WARN not displayed: {relative(path)}")
    for line in wide_lines:
        print(f"WARN wide line: {line}")
    return issues, untested, len(wide_lines)


def check(job):
    name, action, args = job
    try:
        action(*args)
    except (ValueError, OSError, subprocess.TimeoutExpired) as exc:
        return False, f"FAIL {name}: {exc}"
    return True, f"PASS {name}"


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    parser = ArgumentParser(description="Verify the contest handbook templates.")
    parser.add_argument("--quick", action="store_true", help="skip debug builds")
    parser.add_argument("--timeout", type=float, default=20, help="seconds per test run")
    parser.add_argument("--book", action="store_true", help="also compile the Typst book")
    parser.add_argument("only", nargs="*", metavar="PATH",
                        help="run only the tests under these paths (source checks still cover everything)")
    args = parser.parse_args()

    sources = {p for p in (ROOT / "code").rglob("*") if p.is_file()}
    sources |= {p for p in PROBLEMS.rglob("*.cpp") if not p.name.endswith(".test.cpp")}
    tests = sorted([*(ROOT / "tests").rglob("*.test.cpp"), *PROBLEMS.rglob("*.test.cpp")])
    BUILD.mkdir(parents=True, exist_ok=True)
    # Each replacement test pastes its Info and Tag immediately before the unmodified tree.
    lazy = read(ROOT / "code/ds/lseg.cpp")
    body = lazy[lazy.index("struct LazySeg {"):]
    (BUILD / "lazy-seg-body.h").write_text(body, encoding="utf-8")
    issues, untested, wide_lines = check_sources(sources, tests)
    failures = 0
    for name, errors in issues.items():
        if errors:
            print(f"FAIL {name}: {'; '.join(errors)}")
            failures += 1
        else:
            print(f"PASS {name}")

    jobs = [(relative(src) + " (syntax)", syntax_check, (src,))
            for src in sorted(untested) if src.suffix == ".cpp"]
    for src in tests:
        for mode in (["release"] if args.quick else MODES):
            jobs.append((f"{relative(src)} ({mode})", build_and_run, (src, mode, args.timeout)))
    if args.only:
        prefixes = [Path(p).resolve() for p in args.only]
        jobs = [job for job in jobs
                if any(job[2][0].is_relative_to(prefix) for prefix in prefixes)]
    # 每个 g++ 进程编译 bits/stdc++.h 要占几百 MB 内存；默认最多 4 路并行，可用环境变量 ACM_TEST_JOBS 调整。
    workers = int(os.environ.get("ACM_TEST_JOBS", "0")) or min(4, os.cpu_count() or 1)
    with ThreadPoolExecutor(max_workers=workers) as pool:
        for ok, line in pool.map(check, jobs):
            print(line, flush=True)
            failures += not ok
    total = len(issues) + len(jobs)
    if args.book:
        ok, line = check(("book/main.typ", build_book, ()))
        print(line)
        failures += not ok
        total += 1
    print(f"passed {total - failures}, failed {failures}, wide lines {wide_lines}")
    return bool(failures)


if __name__ == "__main__":
    sys.exit(main())
