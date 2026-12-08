#include "main_server.h"
#include <asio/io_context.hpp>
#include <asio/ip/address.hpp>
#include <asio/ip/tcp.hpp>
#include <asio/read_until.hpp>
#include <asio/write.hpp>
#include <exception>
#include <iostream>
#include <memory>
#include <thread>

using asio::ip::tcp;

MainServer::MainServer(asio::io_context& ioContext, std::string ip, int port) : ioContext(ioContext)
{
    this->tcpAcceptor = std::make_unique<tcp::acceptor>(
        ioContext,
        tcp::endpoint(
            asio::ip::make_address(ip),
            port
        )
    );


};

void MainServer::spin(){

    


    while(true){
        
        std::cout << "waiting for a connection.." << std::endl;

        std::unique_ptr<asio::ip::tcp::socket> socket = std::make_unique<asio::ip::tcp::socket>(tcpAcceptor->accept());

        std::cout << "connected: " << socket->remote_endpoint() << std::endl;

        std::thread(
            &MainServer::connectionThread,
            this,
            std::move(socket)
        ).detach();

    }
}

void MainServer::connectionThread(std::unique_ptr<tcp::socket> socket){

    try {

        char buffer[256];

        size_t length = socket->read_some(asio::buffer(buffer));

        std::string data(buffer, length);

        std::cout << "socket data:\n" << data << std::endl;
        
        // Send a basic HTTP response
        std::string body = "<h1>hello</h1>";

        std::string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Content-Length: " + std::to_string(body.size()) + "\r\n"
            "Connection: close\r\n"
            "\r\n" +
            body;

        asio::write(*socket, asio::buffer(response));

        socket->shutdown(tcp::socket::shutdown_both);
        socket->close();

    } catch (const std::exception& e) {
        std::cerr << "Connection error: " << e.what() << std::endl;
    }

}