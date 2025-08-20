#pragma once
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <iostream>
#include "CustomException.h"

#pragma comment(lib, "ws2_32.lib")

class NetworkClient {
    SOCKET sock {INVALID_SOCKET};
public:
    ~NetworkClient() {
        if (sock != INVALID_SOCKET) {
            closesocket(sock);
            WSACleanup();
        }
    }

    void connectTo(const std::string& host, uint16_t port) {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
            throw LibraryException("WSAStartup failed");
        }

        sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (sock == INVALID_SOCKET) {
            WSACleanup();
            throw LibraryException("socket() failed");
        }

        sockaddr_in server{};
        server.sin_family = AF_INET;
        server.sin_port = htons(port);
        //    allow both DNS name and dotted-quad 
        unsigned long addr = inet_addr(host.c_str());
        if (addr == INADDR_NONE) {
         
            addr = inet_addr("127.0.0.1");
        }
        server.sin_addr.S_un.S_addr = addr;

        if (connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
            closesocket(sock); sock = INVALID_SOCKET; WSACleanup();
            throw LibraryException("connect() failed (is the server running?)");
        }
    }

    std::string sendAndReceive(const std::string& msg) {
        if (sock == INVALID_SOCKET) throw LibraryException("client not connected");
        int sent = send(sock, msg.c_str(), (int)msg.size(), 0);
        if (sent == SOCKET_ERROR) throw LibraryException("send() failed");

        char buffer[1024]{};
        int bytes = recv(sock, buffer, sizeof(buffer)-1, 0);
        if (bytes == SOCKET_ERROR || bytes == 0) throw LibraryException("recv() failed or connection closed");
        buffer[bytes] = '\0';
        return std::string(buffer);
    }
};
