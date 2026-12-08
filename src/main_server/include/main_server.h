#pragma once

#include <asio/io_context.hpp>
#include <asio/ip/tcp.hpp>
#include <memory>

using asio::ip::tcp;

class MainServer{

public:
    MainServer(asio::io_context& ioContext, std::string ip = "127.0.0.1", int port = 8080);

    void spin();
private:
    void connectionThread(std::unique_ptr<tcp::socket> socket);

private:
    asio::io_context& ioContext;
    std::unique_ptr<tcp::acceptor> tcpAcceptor;

};