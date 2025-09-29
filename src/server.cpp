#include <grpcpp/grpcpp.h>
#include <grpcpp/health_check_service_interface.h>
#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <chrono>

#include "hello.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using grpc::ServerWriter;
using grpc::ServerReader;
using grpc::ServerReaderWriter;

using hello::HelloService;
using hello::HelloRequest;
using hello::HelloResponse;

class HelloServiceImpl final : public HelloService::Service {
public:
    Status SayHello(ServerContext* context, const HelloRequest* request,
                    HelloResponse* response) override {
        std::cout << "receive : " << request->name() 
                  << ", age: " << request->age() << std::endl;
        
        response->set_message("Hello, " + request->name() + ", i'm" + 
                              std::to_string(request->age()) + "years old");
        response->set_response_count(1);
        
        return Status::OK;
    }

    Status SayHelloStream(ServerContext* context, const HelloRequest* request,
                          ServerWriter<HelloResponse>* writer) override {
        std::cout << "receive server stream rpc request: " << request->name() << std::endl;
        
        for (int i = 1; i <= 5; ++i) {
            HelloResponse response;
            response.set_message("stream message " + std::to_string(i) + " to " + request->name());
            response.set_response_count(i);
            
            writer->Write(response);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        
        return Status::OK;
    }

    Status SayHelloClientStream(ServerContext* context, ServerReader<HelloRequest>* reader,
                               HelloResponse* response) override {
        std::cout << "receive client stream rpc request " << std::endl;
        
        HelloRequest request;
        int count = 0;
        std::string all_names;
        
        while (reader->Read(&request)) {
            count++;
            std::cout << "receive client stream message " << count << ": " << request.name() << std::endl;
            if (!all_names.empty()) all_names += ", ";
            all_names += request.name();
        }
        
        response->set_message("receive " + std::to_string(count) + " client message: " + all_names);
        response->set_response_count(count);
        
        return Status::OK;
    }

    Status SayHelloBidirectional(ServerContext* context,
                                 ServerReaderWriter<HelloResponse, HelloRequest>* stream) override {
        std::cout << "receive double direct stream rpc request" << std::endl;
        
        HelloRequest request;
        int response_count = 0;
        
        while (stream->Read(&request)) {
            response_count++;
            std::cout << "receive double steam message: " << request.name() << std::endl;
            
            HelloResponse response;
            response.set_message("double receive " + std::to_string(response_count) + " to " + request.name());
            response.set_response_count(response_count);
            
            stream->Write(response);
        }
        
        return Status::OK;
    }
};

void RunServer() {
    std::string server_address("0.0.0.0:50051");
    HelloServiceImpl service;

    ServerBuilder builder;
    
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    
    builder.RegisterService(&service);
    
    grpc::EnableDefaultHealthCheckService(true);
    
    grpc::reflection::InitProtoReflectionServerBuilderPlugin();
    builder.AddChannelArgument(GRPC_ARG_KEEPALIVE_TIME_MS, 10000);
    builder.AddChannelArgument(GRPC_ARG_KEEPALIVE_TIMEOUT_MS, 5000);
    builder.AddChannelArgument(GRPC_ARG_KEEPALIVE_PERMIT_WITHOUT_CALLS, 1);
    
    std::unique_ptr<Server> server(builder.BuildAndStart());
    std::cout << "gRPC service start, address: " << server_address << std::endl;
    std::cout << "press Ctrl+C stop service." << std::endl;

    server->Wait();
}

int main(int argc, char** argv) {
    try {
        RunServer();
    } catch (const std::exception& e) {
        std::cerr << "server failed: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
