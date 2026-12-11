#include "main_server.h"
#include "file_reader.h"
#include "request_router.h"
#include <asio/error_code.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/address.hpp>
#include <asio/ip/tcp.hpp>
#include <asio/read_until.hpp>
#include <asio/write.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/beast/core/error.hpp>
#include <boost/beast/core/flat_buffer.hpp>
#include <boost/beast/core/tcp_stream.hpp>
#include <boost/beast/http/error.hpp>
#include <boost/beast/http/impl/read.hpp>
#include <boost/beast/http/impl/write.hpp>
#include <boost/beast/http/message_fwd.hpp>
#include <boost/beast/http/status.hpp>
#include <boost/beast/http/string_body_fwd.hpp>
#include <chrono>
#include <exception>
#include <iostream>
#include <memory>
#include <thread>
#include <boost/beast.hpp>



MainServer::MainServer(boost::asio::io_context& ioContext) : ioContext(ioContext)
{
    this->requestRouter = std::make_unique<RequestRouter>();

    serverUp = false;

    tcpAcceptor = std::make_unique<boost::asio::ip::tcp::acceptor>(
        ioContext
    );


    tcpAcceptor->open(tcp::v4());

    try{
        tcpAcceptor->bind({
            boost::asio::ip::make_address("127.0.0.1"),
            8080
        });
        tcpAcceptor->listen();

        serverUp = true;
    } catch (std::exception& startupException) {
        std::cout << "error when binding tcp acceptor: " << startupException.what() << std::endl;
    }

};

bool MainServer::spin()
{

    if(!serverUp){
        return false; 
    }

    while (serverUp)
    {
        std::cout << "waiting for a connection.." << std::endl;

        try
        {
            boost::asio::ip::tcp::socket connection =
                tcpAcceptor->accept();

            auto stream = std::make_unique<beast::tcp_stream>(
                std::move(connection)
            );

            std::cout << "connected: "
                      << stream->socket().remote_endpoint()
                      << std::endl;

            std::thread(
                &MainServer::connectionThread,
                this,
                std::move(stream)
            ).detach();
        }
        catch (const std::exception& e)
        {
            if(!serverUp){ // Interrupted system call [system:4 at /usr/include/boost/asio/detail/reactive_socket_service.hpp:507 in function 'accept']

                break;
            }

            std::cerr << "connection error: " << e.what() << std::endl;
        }
    }

    return true;
}


void MainServer::connectionThread(std::unique_ptr<beast::tcp_stream> stream){

    boost::asio::ip::tcp::endpoint remoteEndpoint;
    
    try {

        try {
            remoteEndpoint = stream->socket().remote_endpoint();
        } catch (std::exception& e) {
            std::cerr << "failed to get remote endpoint: " << e.what() << std::endl;
            return;
        }

        beast::flat_buffer buffer;
        beast::http::request<beast::http::string_body> httpRequest;
        beast::error_code streamError;

        while(true){

            beast::http::read(*stream, buffer, httpRequest, streamError);

            if(streamError == boost::beast::http::error::end_of_stream){
                std::cerr << "Client forcefully closed connection: " << streamError.message() << std::endl;
                break;
            }

            if(streamError){
                std::cerr << "HTTP read error: " << streamError.message() << std::endl;
                break;

            }
            
            std::cout << "Method: " << httpRequest.method_string() << std::endl;
            std::cout << "Target: " << httpRequest.target() << std::endl;
            std::cout << "Body: " << httpRequest.body() << std::endl;

            if (!httpRequest.keep_alive()) {
                std::cout << "client closing connection\n";
                break;
            }

            requestRouter->route(httpRequest);

        }

    }catch(const std::exception& e){
        std::cout << "error occured in connection thread: " << e.what();
    }

    std::cout << "releasing connection: " << remoteEndpoint << std::endl;

    try{
    
        // Explicitly close connection
        stream->socket().shutdown(
            boost::asio::ip::tcp::socket::shutdown_both
        );

        stream->socket().close();
    } catch(std::exception& e){
        std::cout << "failed to gracefully close the stream: " << e.what();
    }



}
