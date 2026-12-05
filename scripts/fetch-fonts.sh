#!/usr/bin/env bash
# 下载编译本书所需的字体到指定目录（默认 build/fonts），供 CI 和没有装这些字体的本地环境使用。
# 用法：bash scripts/fetch-fonts.sh [目录]
# 然后：typst compile --root . --font-path <目录> --ignore-system-fonts book/main.typ build/book.pdf
#
# 每个文件都固定了版本和 SHA-256：上游换了文件内容时校验会失败，而不会悄悄换掉书的字形。
# 目录里已有且校验通过的文件不会重新下载，所以 CI 可以缓存这个目录。
# Libertinus Serif 与 New Computer Modern Math 由 Typst 自带，不需要下载。
set -euo pipefail

dest="${1:-build/fonts}"
mkdir -p "$dest"
cd "$dest"

# 下载一个文件并校验；已存在且校验通过时跳过。参数：文件名 网址 SHA-256
fetch() {
    local name="$1" url="$2" sum="$3"
    if [ -f "$name" ] && echo "$sum  $name" | sha256sum -c --status; then
        return
    fi
    curl -fsSL --retry 3 -o "$name.part" "$url"
    mv "$name.part" "$name"
    echo "$sum  $name" | sha256sum -c --quiet
}

# 正文与标题：思源宋体（OFL-1.1），只取简体中文子集的三个字重。
# 正文按字重 400 请求，没有 Regular 时取最接近的 Medium；加粗取 Heavy；标题用 Bold。
# 不要补下 Regular：那样正文会变细，和一直以来的版面不同。
han="https://raw.githubusercontent.com/adobe-fonts/source-han-serif/7889f11bf31170b5d092a083b357c8c8130f89e0/SubsetOTF/CN"
fetch SourceHanSerifCN-Medium.otf "$han/SourceHanSerifCN-Medium.otf" \
    f7906890686d17e122980efd2d6097d1caefed76312994baeaf220819e818f3a
fetch SourceHanSerifCN-Bold.otf "$han/SourceHanSerifCN-Bold.otf" \
    4ee555ae58b3d22f6a95c2c494f2c36b7cccfc1d2224635f6461a03756f0e3c1
fetch SourceHanSerifCN-Heavy.otf "$han/SourceHanSerifCN-Heavy.otf" \
    053e911fdb1a55d4d8512a1f11203f1fb9a7291e34bc260474b8c80358c69fa6

# 章首的「第几章」：霞鹜文楷（OFL-1.1）。
fetch LXGWWenKai-Regular.ttf \
    https://github.com/lxgw/LxgwWenKai/releases/download/v1.530/LXGWWenKai-Regular.ttf \
    2d73eea94ad808999d90c0000c239a84a33b09d4bc6ab6c5b8bbf1eda8a7fc8b

# 代码：JetBrains Mono 的 Nerd Font 等宽版（OFL-1.1），族名 JetBrainsMono NFM。
fetch JetBrainsMono.tar.xz \
    https://github.com/ryanoasis/nerd-fonts/releases/download/v3.5.1/JetBrainsMono.tar.xz \
    04d5e8f903693f9dd13e16f867e994834e681eb3c72c0d337a770dcda09010cf
tar -xJf JetBrainsMono.tar.xz --wildcards 'JetBrainsMonoNerdFontMono-*.ttf'

# 代码里的中文：HarmonyOS Sans SC，从华为官方下载（HarmonyOS Sans 字体许可协议，可免费使用）。
fetch HarmonyOS-Sans.zip \
    https://developer.huawei.com/images/download/general/HarmonyOS-Sans.zip \
    fb02c86e358cd9aad8d4dfa957ee502381e7ee2e94499a9133add4324b6ce69a
unzip -joq HarmonyOS-Sans.zip 'HarmonyOS Sans/HarmonyOS_Sans_SC/*.ttf'
