#include "main_server.h"
#include "file_reader.h"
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

    try {

        
        beast::flat_buffer buffer;
        beast::http::request<beast::http::string_body> httpRequest;

        beast::error_code readError;
        beast::http::read(*stream, buffer, httpRequest, readError);


        if(readError){
            std::cerr << "HTTP read error: "
                  << readError.message() << std::endl;
            return;

        }
        
        std::cout << "Method: "
              << httpRequest.method_string() << std::endl;

        std::cout << "Target: "
                << httpRequest.target() << std::endl;

        std::cout << "Body: "
                << httpRequest.body() << std::endl;

        // Construct response
        beast::http::response<beast::http::string_body> response{
            beast::http::status::ok,
            httpRequest.version()
        };

        response.set(
            beast::http::field::server,
            "WebRTC-Renderer"
        );

        response.keep_alive(false);


        if (httpRequest.method() == beast::http::verb::get)
        {
            std::string target(httpRequest.target());

            // Remove query parameters
            const auto queryPosition = target.find('?');

            if (queryPosition != std::string::npos)
                target.resize(queryPosition);

            std::filesystem::path requestedFile;

            std::string contentType;

            if (target == "/")
            {
                requestedFile = "index.html";
                contentType = "text/html; charset=utf-8";
            }
            else if (target == "/css/style.css")
            {
                requestedFile = "css/style.css";
                contentType = "text/css; charset=utf-8";
            }
            else if (target == "/js/app.js")
            {
                requestedFile = "js/app.js";
                contentType = "application/javascript; charset=utf-8";
            }
            else
            {
                response.result(beast::http::status::not_found);
                response.set(
                    beast::http::field::content_type,
                    "text/plain; charset=utf-8"
                );

                response.body() = "404 - Not Found";
            }

            if (!requestedFile.empty())
            {
                std::string fileContent;

                if (FileReader::readTextFile(requestedFile, fileContent))
                {
                    response.result(beast::http::status::ok);
                    response.set(
                        beast::http::field::content_type,
                        contentType
                    );

                    response.body() = std::move(fileContent);
                }
                else
                {
                    response.result(
                        beast::http::status::internal_server_error
                    );

                    response.set(
                        beast::http::field::content_type,
                        "text/plain; charset=utf-8"
                    );

                    response.body() = "500 - Internal Server Error";
                }
            }
        }


        response.prepare_payload();

        // Send response
        beast::http::write(*stream, response);


    }catch(const std::exception& e){
        std::cout << "error occured in connection thread: " << e.what();
    }

    std::cout << "releasing connection: " << stream->socket().remote_endpoint() << std::endl;

    try{
        // Explicitly close connection
        stream->socket().shutdown(
            boost::asio::ip::tcp::socket::shutdown_both
        );

        stream->socket().close();
    } catch(std::exception& e){
        std::cout << "failed to close the connection: " << e.what();
    }



}
