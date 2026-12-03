@echo off
g++ -std=c++17 -O2 -Wall sol.cpp -o stress-sol.exe || exit /b 2
g++ -std=c++17 -O2 -Wall brute.cpp -o stress-brute.exe || exit /b 2
g++ -std=c++17 -O2 -Wall gen.cpp -o stress-gen.exe || exit /b 2

for /l %%i in (1,1,100) do (
    stress-gen.exe %%i > stress.in || (echo Generator failed at %%i & goto :failed)
    stress-sol.exe < stress.in > stress.out || (echo sol failed: %%i & goto :failed)
    stress-brute.exe < stress.in > stress.ans || (echo brute failed: %%i & goto :failed)
    fc /b stress.out stress.ans > nul
    if errorlevel 2 (echo Compare failed at %%i & goto :failed)
    if errorlevel 1 (echo Mismatch at seed %%i: kept stress.in & goto :mismatch)
)
echo 100 cases matched.
exit /b 0

:failed
exit /b 2

:mismatch
exit /b 1
