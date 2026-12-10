#include <memory>

#include "main_server.h"


int main()
{

    boost::asio::io_context asioContext;

    std::unique_ptr<MainServer> mainServer = std::make_unique<MainServer>(
        asioContext
    );
    
    mainServer->spin();


    return 0;
}
