# gRPC C++ 测试项目

这是一个基于gRPC的C++客户端和服务端测试项目，演示了四种不同类型的gRPC通信模式。

## 项目结构

```
test_grpc/
├── proto/                    # Protocol Buffers定义文件
│   └── hello.proto          # 服务接口定义
├── src/                     # 源代码
│   ├── server.cpp          # gRPC服务端实现
│   └── client.cpp          # gRPC客户端实现
├── scripts/                 # 构建和运行脚本
│   ├── build.bat           # 构建脚本
│   ├── run_server.bat      # 运行服务器脚本
│   ├── run_client.bat      # 运行客户端脚本
│   └── test.bat            # 自动测试脚本
├── CMakeLists.txt          # CMake构建配置
└── README.md               # 项目说明文档
```

## 功能特性

### 四种gRPC通信模式

1. **简单RPC (Unary RPC)**
   - 客户端发送一个请求，服务端返回一个响应
   - 方法：`SayHello`

2. **服务端流式RPC (Server Streaming RPC)**
   - 客户端发送一个请求，服务端返回多个响应流
   - 方法：`SayHelloStream`

3. **客户端流式RPC (Client Streaming RPC)**
   - 客户端发送多个请求流，服务端返回一个响应
   - 方法：`SayHelloClientStream`

4. **双向流式RPC (Bidirectional Streaming RPC)**
   - 客户端和服务端都可以发送多个消息
   - 方法：`SayHelloBidirectional`

## 环境要求

### 必需软件

- **Visual Studio 2019** 或更高版本（包含C++开发工具）
- **CMake 3.15+**
- **gRPC C++库**
- **Protocol Buffers C++库**

### 安装gRPC和Protocol Buffers

#### 方法1：使用vcpkg（推荐）

```bash
# 安装vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# 安装gRPC和protobuf
.\vcpkg install grpc:x64-windows
.\vcpkg install protobuf:x64-windows

# 集成到Visual Studio
.\vcpkg integrate install
```

#### 方法2：手动编译

参考 [gRPC C++ 快速开始指南](https://grpc.io/docs/languages/cpp/quickstart/)

## 构建和运行

### 1. 构建项目

```bash
# 运行构建脚本
scripts\build.bat
```

或者手动构建：

```bash
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

### 2. 运行测试

#### 方法1：自动测试（推荐）

```bash
# 运行完整测试（自动启动服务器和客户端）
scripts\test.bat
```

#### 方法2：手动测试

**终端1 - 启动服务器：**
```bash
scripts\run_server.bat
```

**终端2 - 运行客户端：**
```bash
scripts\run_client.bat
```

## 测试说明

### 服务端功能

- 监听端口：`50051`
- 支持四种RPC模式
- 包含健康检查和反射服务
- 支持连接保活

### 客户端功能

- 自动连接到 `localhost:50051`
- 依次测试所有四种RPC模式
- 包含错误处理和状态检查
- 支持自定义服务器地址

### 测试输出示例

```
=== 简单RPC调用 ===
发送请求: 张三, 年龄: 25
收到响应: Hello, 张三! 你今年25岁。
响应计数: 1

=== 服务端流式RPC调用 ===
发送请求: 李四, 年龄: 30
收到流式响应: 流式消息 1 给 李四
收到流式响应: 流式消息 2 给 李四
...

=== 客户端流式RPC调用 ===
发送客户端流消息: Alice
发送客户端流消息: Bob
...
收到服务器响应: 收到 4 个客户端消息: Alice, Bob, Charlie, David

=== 双向流式RPC调用 ===
发送双向流消息: Eve
收到双向流响应: 双向流响应 1 给 Eve
...
```

## 开发说明

### 添加新的RPC方法

1. 在 `proto/hello.proto` 中定义新的服务方法
2. 重新生成protobuf文件：
   ```bash
   protoc --cpp_out=. --grpc_out=. --plugin=protoc-gen-grpc=grpc_cpp_plugin proto/hello.proto
   ```
3. 在服务端实现新方法
4. 在客户端添加调用代码

### 调试技巧

- 使用gRPC反射服务进行调试
- 启用详细日志：`export GRPC_VERBOSITY=DEBUG`
- 使用grpcurl工具测试服务：
  ```bash
  grpcurl -plaintext localhost:50051 list
  grpcurl -plaintext localhost:50051 hello.HelloService/SayHello
  ```

## 故障排除

### 常见问题

1. **找不到gRPC库**
   - 确保已正确安装gRPC和protobuf
   - 检查CMake是否能找到这些库

2. **编译错误**
   - 确保使用C++17标准
   - 检查Visual Studio版本兼容性

3. **连接失败**
   - 确保服务器已启动
   - 检查端口是否被占用
   - 验证防火墙设置

4. **protobuf文件生成失败**
   - 确保protoc和grpc_cpp_plugin在PATH中
   - 检查.proto文件语法

## 许可证

本项目仅用于学习和测试目的。
