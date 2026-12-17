#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

void wcharSetting() {
    std::wcout.imbue(std::locale("kor"));
    std::wcin.imbue(std::locale("kor"));
}

int main()
{
    wcharSetting();

    WSAData wsaData;
    SOCKET hSocket;
    SOCKADDR_IN servAddr;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        std::wcout << L"초기화 실패" << std::endl;
    }

    hSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (hSocket == INVALID_SOCKET)
    {
        std::wcout << L"socket() 실패" << std::endl;
    }

    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(20004);
    inet_pton(AF_INET, "127.0.0.1", &servAddr.sin_addr);
    if (bind(hSocket, (SOCKADDR*)&servAddr, sizeof(servAddr)) == SOCKET_ERROR)
    {
        std::wcout << L"bind() 실패" << std::endl;
    }

    if (listen(hSocket, 5) == SOCKET_ERROR)
    {
        std::wcout << L"listen() 실패" << std::endl;
    }

    SOCKADDR_IN clientAddr;
    SOCKET      clientSocket;
    int         sizeClientAddr = sizeof(clientAddr);

    clientSocket = accept(hSocket, (SOCKADDR*)&clientAddr, &sizeClientAddr);
    if (clientSocket == SOCKET_ERROR)
    {
        std::wcout << L"accept() 실패" << std::endl;
    }

    char sendData[255] = "Hello";
    send(clientSocket, sendData, strlen(sendData) + 1, 0);

    closesocket(clientSocket);
    closesocket(hSocket);
    WSACleanup();

    return 0;
}

