#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <nlohmann/json.hpp>

#pragma comment(lib, "Ws2_32.lib")

using json = nlohmann::json;

struct MapObject
{
    int Id;
    std::string Name;
    double Lat;
    double Lon;
    double Distance;
    double Altitude;
    double Speed;
};

int main()
{
    const int listenPort = 5000;

    // Winsock başlat
    WSADATA wsaData;
    int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (wsaResult != 0)
    {
        std::cerr << "WSAStartup failed: " << wsaResult << std::endl;
        return 1;
    }

    // UDP socket oluştur
    SOCKET udpSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (udpSocket == INVALID_SOCKET)
    {
        std::cerr << "Socket creation failed." << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(listenPort);

    // Port bind
    if (bind(udpSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cerr << "Bind failed." << std::endl;
        closesocket(udpSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "UDP Receiver listening on port "
        << listenPort << "..." << std::endl;

    char buffer[4096];

    while (true)
    {
        try
        {
            sockaddr_in clientAddr{};
            int clientAddrSize = sizeof(clientAddr);

            int receivedBytes = recvfrom(
                udpSocket,
                buffer,
                sizeof(buffer) - 1,
                0,
                (sockaddr*)&clientAddr,
                &clientAddrSize
            );

            if (receivedBytes == SOCKET_ERROR)
            {
                std::cerr << "Receive failed." << std::endl;
                continue;
            }

            buffer[receivedBytes] = '\0';

            std::string jsonStr(buffer);

            json j = json::parse(jsonStr);

            MapObject mapObject;

            mapObject.Id = j["Id"];
            mapObject.Name = j["Name"];
            mapObject.Lat = j["Lat"];
            mapObject.Lon = j["Lon"];
            mapObject.Distance = j["Distance"];
            mapObject.Altitude = j["Altitude"];
            mapObject.Speed = j["Speed"];

            char clientIp[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);

            std::cout << "----- DATA RECEIVED -----" << std::endl;
            std::cout << "From      : "
                << clientIp << ":" << ntohs(clientAddr.sin_port) << std::endl;

            std::cout << "Id        : " << mapObject.Id << std::endl;
            std::cout << "Name      : " << mapObject.Name << std::endl;
            std::cout << "Latitude  : " << mapObject.Lat << std::endl;
            std::cout << "Longitude : " << mapObject.Lon << std::endl;
            std::cout << "Distance  : " << mapObject.Distance << " m" << std::endl;
            std::cout << "Altitude  : " << mapObject.Altitude << " m" << std::endl;
            std::cout << "Speed     : " << mapObject.Speed << " m/s" << std::endl;
            std::cout << std::endl;
        }
        catch (const std::exception& ex)
        {
            std::cerr << "Error: " << ex.what() << std::endl;
        }
    }

    closesocket(udpSocket);
    WSACleanup();

    return 0;
}