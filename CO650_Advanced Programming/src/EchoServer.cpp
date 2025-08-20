
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }

    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSock == INVALID_SOCKET) {
        std::cerr << "socket() failed\n";
        WSACleanup();
        return 2;
    }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_addr.S_un.S_addr = INADDR_ANY;
    server.sin_port = htons(54000);

    if (bind(listenSock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        std::cerr << "bind() failed\n";
        closesocket(listenSock);
        WSACleanup();
        return 3;
    }

    if (listen(listenSock, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen() failed\n";
        closesocket(listenSock);
        WSACleanup();
        return 4;
    }

    std::cout << "EchoServer listening on port 54000...\n";
    sockaddr_in client{};
    int clientSize = sizeof(client);
    SOCKET clientSock = accept(listenSock, (sockaddr*)&client, &clientSize);
    if (clientSock == INVALID_SOCKET) {
        std::cerr << "accept() failed\n";
        closesocket(listenSock);
        WSACleanup();
        return 5;
    }
    std::cout << "Client connected.\n";

    char buffer[1024];
    int bytes;
    while ((bytes = recv(clientSock, buffer, sizeof(buffer), 0)) > 0) {
        send(clientSock, buffer, bytes, 0);
    }

    closesocket(clientSock);
    closesocket(listenSock);
    WSACleanup();
    std::cout << "Server shut down.\n";
    return 0;
}
