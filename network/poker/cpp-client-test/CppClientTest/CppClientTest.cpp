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

    if (connect(hSocket, (SOCKADDR*)&servAddr, sizeof(servAddr)) == SOCKET_ERROR)
    {
        std::wcout << L"connect() 실패" << std::endl;
    }

    int recvSize;
    char recvData[255];
    recvSize = recv(hSocket, recvData, sizeof(recvData), 0);
    if (recvSize == -1)
    {
        std::wcout << L"recv() 실패" << std::endl;
    }

    std::printf("recv message[%d] : %s\n", recvSize, recvData);

    closesocket(hSocket);
    WSACleanup();

    system("pause");

    return 0;
}

