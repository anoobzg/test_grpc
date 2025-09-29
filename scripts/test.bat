@echo off
echo 运行gRPC测试...

REM 启动服务器（后台运行）
echo 启动服务器...
start /B cmd /c "cd build\Release && server.exe"

REM 等待服务器启动
echo 等待服务器启动...
timeout /t 3 /nobreak > nul

REM 运行客户端测试
echo 运行客户端测试...
cd build\Release
client.exe

REM 停止服务器
echo 停止服务器...
taskkill /f /im server.exe > nul 2>&1

echo 测试完成！
pause
