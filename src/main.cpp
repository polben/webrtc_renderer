#include <memory>
#include <iostream>
#include <csignal>
#include <boost/asio/signal_set.hpp>
#include <thread>

#include "main_server.h"

int main()
{

    boost::asio::io_context asioContext;

    auto mainServer = std::make_unique<MainServer>(asioContext);

    boost::asio::signal_set signals(asioContext, SIGINT, SIGTERM);

    signals.async_wait(
        [&mainServer](const boost::system::error_code& ec, int)
        {
            if (!ec)
            {
                std::cout << "\nShutdown signal received!\n";
                mainServer->stop();
            }
        }
    );

    std::thread asioThread([&asioContext]()
    {
        asioContext.run();
    });

    bool result = mainServer->spin();

    asioContext.stop();
    asioThread.join();

    std::cout << (result
        ? "Server exited cleanly\n"
        : "Server exited with failure\n");

    return result ? 0 : 1;
}
