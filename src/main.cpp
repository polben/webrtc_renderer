#include <iostream>
#include <string>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    // Create TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    // Allow address reuse
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Configure server address
    sockaddr_in server_address{};

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Bind socket
    if (bind(server_fd, (sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    // Start listening
    if (listen(server_fd, 10) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    std::cout << "HTTP server running at http://localhost:8080\n";

    // Main server loop
    while (true)
    {
        sockaddr_in client_address{};
        socklen_t client_length = sizeof(client_address);

        // Wait for incoming connection
        int client_fd = accept(
            server_fd,
            (sockaddr*)&client_address,
            &client_length
        );

        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        std::cout << "Client connected!\n";

        // Receive HTTP request
        char buffer[4096] = {};

        ssize_t bytes_received = recv(
            client_fd,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        if (bytes_received > 0) {

            std::cout << "HTTP request:\n";
            std::cout << buffer << "\n";

            // Prepare HTML
            std::string html = R"(
                <!DOCTYPE html>
                <html>
                <head>
                    <title>C++ Web Server</title>
                </head>
                <body>
                    <h1>Hello from C++!</h1>
                    <p>Running on Ubuntu using POSIX sockets.</p>
                </body>
                </html>
            )";

            // Construct HTTP response
            std::string response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html; charset=UTF-8\r\n"
                "Content-Length: " + std::to_string(html.size()) + "\r\n"
                "Connection: close\r\n"
                "\r\n" +
                html;

            // Send response
            send(
                client_fd,
                response.c_str(),
                response.size(),
                0
            );
        }

        // Close client connection
        close(client_fd);

        std::cout << "Connection closed.\n\n";
    }

    close(server_fd);

    return 0;
}
