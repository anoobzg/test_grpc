@echo off
echo 构建gRPC C++测试项目...

REM 创建构建目录
if not exist "build" mkdir build
cd build

REM 配置CMake
echo 配置CMake...
cmake .. -G "Visual Studio 16 2019" -A x64
if %errorlevel% neq 0 (
    echo CMake配置失败
    pause
    exit /b 1
)

REM 构建项目
echo 构建项目...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo 构建失败
    pause
    exit /b 1
)

echo 构建完成！
echo 可执行文件位置:
echo   服务端: build\Release\server.exe
echo   客户端: build\Release\client.exe
pause
