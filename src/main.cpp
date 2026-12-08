#include <asio/io_context.hpp>
#include <memory>

#include "main_server.h"


int main()
{

    asio::io_context asioContext;

    std::unique_ptr<MainServer> mainServer = std::make_unique<MainServer>(
        asioContext,
        "127.0.0.1",
        8080
    );
    
    mainServer->spin();


    return 0;
}
