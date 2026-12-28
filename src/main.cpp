#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>

int main(int argc, char** argv) {
#if defined(__aarch64__)
    std::puts("Running on ARM64 architecture");
#elif defined(__x86_64__)
    std::puts("Running on x86_64 architecture");
#else
    std::puts("Running on an unknown architecture");
#endif

    // Convert first command line argument to an integer, default to 6381 if no argument provided
    int port = argc > 1 ? std::atoi(argv[1]) : 6381;

    // Create a network socket on the server, using IPv4 and TCP protocol
    int srv = ::socket(AF_INET, SOCK_STREAM, 0);

    // Check if socket creation was successful
    if (srv < 0) {
        std::perror("Socket creation failed");
        return 1;
    }

    // Enable socket option to reuse the address (SO_REUSEADDR) to avoid "address already in use" errors
    int opt = 1;
    ::setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Define the server address structure describing the IP address and port number
    sockaddr_in addr{};
    addr.sin_family = AF_INET; // Use IPv4
    addr.sin_addr.s_addr = htonl(INADDR_ANY); // Listen on all available network interfaces and convert to network byte order (Big Endian)
    addr.sin_port = htons(static_cast<uint16_t>(port)); // Assign port and convert to network byte order

    // Bind the socket to the specified address and port
    // reinterpret_cast is used to convert the sockaddr_in pointer to a sockaddr pointer, as required by the bind function
    if (::bind(srv, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::perror("Binding socket failed");
        return 1;
    }

    // Start listening for incoming connections on the socket, with a backlog of 16 pending connections
    if (::listen(srv, 16) < 0) {
        std::perror("Listening on socket failed");
        return 1;
    }

    std::printf("Echo server is listening on port %d\n", port);

    while (true) {
        // Accept an incoming connection, creating a new socket for communication with the client
        // Since accept is a blocking call, it will wait until a client connects before proceeding
        int client = ::accept(srv, nullptr, nullptr);

        if (client < 0) {
            std::perror("Failed to accept connection");
            continue; // Continue to the next iteration of the loop to accept new connections
        }

        // Buffer to hold incoming data from the client
        char buffer[1024];
        // Variable to store the number of bytes received from the client
        ssize_t bytes_received;

        // Receive data from the client in a loop until the connection is closed or an error occurs
        while ((bytes_received = ::recv(client, buffer, sizeof(buffer), 0)) > 0) {
            // Echo received data back to client through the socket
            ::send(client, buffer, static_cast<size_t>(bytes_received), 0);
        }

        // Close the client socket after communication is done
        ::close(client);
    }
}