#pragma once

#include "request_router.h"
#include <boost/asio/ip/tcp.hpp>
#include <memory>
#include <boost/beast.hpp>

namespace beast = boost::beast;

using tcp = boost::asio::ip::tcp;



class MainServer{

public:
    MainServer(boost::asio::io_context& ioContext);

    [[nodiscard]]
    bool spin();
    void stop() { serverUp = false; }
private:
    void connectionThread(std::unique_ptr<beast::tcp_stream> stream);
    void send_response(tcp::socket& socket, beast::http::status status, std::string body, std::string content_type = "text/html");
private:
    boost::asio::io_context& ioContext;
    std::unique_ptr<tcp::acceptor> tcpAcceptor;
    bool serverUp = false;
    std::unique_ptr<RequestRouter> requestRouter;
};