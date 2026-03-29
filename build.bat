@echo off
echo === C++ JSON 解析器编译脚本 ===
echo.

echo 正在编译 main.cpp...
echo.

REM 尝试不同的C++编译器
where g++ >nul 2>&1
if %errorlevel% equ 0 (
    echo 使用 g++ 编译器...
    g++ -std=c++11 main.cpp -o main.exe
    if %errorlevel% equ 0 (
        echo 编译成功!
        echo.
        echo 运行程序:
        echo ========================================
        main.exe
        echo ========================================
    ) else (
        echo 编译失败
    )
    goto :end
)

where clang++ >nul 2>&1
if %errorlevel% equ 0 (
    echo 使用 clang++ 编译器...
    clang++ -std=c++11 main.cpp -o main.exe
    if %errorlevel% equ 0 (
        echo 编译成功!
        echo.
        echo 运行程序:
        echo ========================================
        main.exe
        echo ========================================
    ) else (
        echo 编译失败
    )
    goto :end
)

where cl >nul 2>&1
if %errorlevel% equ 0 (
    echo 使用 Visual Studio cl 编译器...
    cl /EHsc main.cpp /Fe:main.exe
    if %errorlevel% equ 0 (
        echo 编译成功!
        echo.
        echo 运行程序:
        echo ========================================
        main.exe
        echo ========================================
    ) else (
        echo 编译失败
    )
    goto :end
)

echo.
echo 错误: 未找到C++编译器
echo.
echo 请安装以下编译器之一:
echo 1. MinGW (g++): https://sourceforge.net/projects/mingw/
echo 2. Visual Studio: https://visualstudio.microsoft.com/
echo 3. Clang: https://releases.llvm.org/
echo.
echo 或者使用在线编译器:
echo - https://replit.com (上传 main.cpp 和 test.json)
echo - https://www.onlinegdb.com (选择C++语言)
echo.

:end
pause