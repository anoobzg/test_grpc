#include <grpcpp/grpcpp.h>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <chrono>

#include "hello.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using grpc::ClientReader;
using grpc::ClientWriter;
using grpc::ClientReaderWriter;

using hello::HelloService;
using hello::HelloRequest;
using hello::HelloResponse;

class HelloClient {
public:
    HelloClient(std::shared_ptr<Channel> channel)
        : stub_(HelloService::NewStub(channel)) {}

    void SayHello(const std::string& name, int age) {
        HelloRequest request;
        request.set_name(name);
        request.set_age(age);

        HelloResponse response;
        ClientContext context;

        std::cout << "\n=== simple rpc request ===" << std::endl;
        std::cout << "send request: " << name << ", age: " << age << std::endl;

        Status status = stub_->SayHello(&context, request, &response);

        if (status.ok()) {
            std::cout << "receive response: " << response.message() << std::endl;
            std::cout << "response count: " << response.response_count() << std::endl;
        } else {
            std::cout << "RPC failed: " << status.error_message() << std::endl;
        }
    }

    void SayHelloStream(const std::string& name, int age) {
        HelloRequest request;
        request.set_name(name);
        request.set_age(age);

        ClientContext context;
        std::unique_ptr<ClientReader<HelloResponse>> reader(
            stub_->SayHelloStream(&context, request));

        std::cout << "\n=== server stream RPC invoke ===" << std::endl;
        std::cout << "send request: " << name << ", age: " << age << std::endl;

        HelloResponse response;
        while (reader->Read(&response)) {
            std::cout << "receive stream response: " << response.message() << std::endl;
            std::cout << "response : " << response.response_count() << std::endl;
        }

        Status status = reader->Finish();
        if (!status.ok()) {
            std::cout << "stream RPC invoke failed: " << status.error_message() << std::endl;
        }
    }

    void SayHelloClientStream() {
        ClientContext context;
        HelloResponse response;
        std::unique_ptr<ClientWriter<HelloRequest>> writer(
            stub_->SayHelloClientStream(&context, &response));

        std::cout << "\n=== client RPC request ===" << std::endl;

        std::vector<std::string> names = {"Alice", "Bob", "Charlie", "David"};
        for (size_t i = 0; i < names.size(); ++i) {
            HelloRequest request;
            request.set_name(names[i]);
            request.set_age(20 + i);

            std::cout << "send client stream message: " << names[i] << std::endl;
            if (!writer->Write(request)) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }

        writer->WritesDone();
        Status status = writer->Finish();

        if (status.ok()) {
            std::cout << "receive server response: " << response.message() << std::endl;
            std::cout << "response count: " << response.response_count() << std::endl;
        } else {
            std::cout << "client RPC failed: " << status.error_message() << std::endl;
        }
    }

    void SayHelloBidirectional() {
        ClientContext context;
        std::unique_ptr<ClientReaderWriter<HelloRequest, HelloResponse>> stream(
            stub_->SayHelloBidirectional(&context));

        std::cout << "\n=== d stream RPC invoke ===" << std::endl;

        std::thread reader_thread([&stream]() {
            HelloResponse response;
            while (stream->Read(&response)) {
                std::cout << "receive d stream response: " << response.message() << std::endl;
                std::cout << "response count: " << response.response_count() << std::endl;
            }
        });

        std::vector<std::string> names = {"Eve", "Frank", "Grace"};
        for (size_t i = 0; i < names.size(); ++i) {
            HelloRequest request;
            request.set_name(names[i]);
            request.set_age(25 + i);

            std::cout << "send stream d rpc : " << names[i] << std::endl;
            if (!stream->Write(request)) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        stream->WritesDone();
        reader_thread.join();

        Status status = stream->Finish();
        if (!status.ok()) {
            std::cout << "d stream RPC invoke: " << status.error_message() << std::endl;
        }
    }

private:
    std::unique_ptr<HelloService::Stub> stub_;
};

int main(int argc, char** argv) {
    std::string server_address("localhost:50051");
    
    if (argc > 1) {
        server_address = argv[1];
    }

    std::cout << "connect gRPC server: " << server_address << std::endl;

    auto channel = grpc::CreateChannel(server_address, grpc::InsecureChannelCredentials());
    HelloClient client(channel);

    std::this_thread::sleep_for(std::chrono::seconds(1));

    try {
        client.SayHello("zhang san", 25);
        std::this_thread::sleep_for(std::chrono::seconds(1));

        client.SayHelloStream("li si", 30);
        std::this_thread::sleep_for(std::chrono::seconds(1));

        client.SayHelloClientStream();
        std::this_thread::sleep_for(std::chrono::seconds(1));

        client.SayHelloBidirectional();
        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::cout << "\n=== all test finished ===" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "client failed: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
