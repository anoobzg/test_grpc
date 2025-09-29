@echo off
echo 安装gRPC C++项目依赖...

echo 检查是否已安装vcpkg...
if not exist "C:\vcpkg\vcpkg.exe" (
    echo 下载并安装vcpkg...
    git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
    cd C:\vcpkg
    call bootstrap-vcpkg.bat
    cd %~dp0
) else (
    echo vcpkg已安装
)

echo 安装gRPC和protobuf...
C:\vcpkg\vcpkg.exe install grpc:x64-windows
C:\vcpkg\vcpkg.exe install protobuf:x64-windows

echo 集成到Visual Studio...
C:\vcpkg\vcpkg.exe integrate install

echo 依赖安装完成！
echo 请重新打开Visual Studio或重新加载CMake项目
pause
