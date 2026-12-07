#include <iostream>
#include <string>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <asio.hpp>

#include "file_reader.h"

int main()
{
    asio::io_context io;

    std::cout << "Standalone Asio is working!" << std::endl;

    
    return 0;
}
