#include <iostream>
#include <string>


#ifdef _WIN32
    #include <winsock2.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

using namespace std;

int main() {
    cout << "========================================\n";
    cout << "   SERVER GACHA FRIEREN MENYALA\n";
    cout << "   Menunggu data dari Klien...\n";
    cout << "========================================\n";

    int PORT = 8080;

#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "[X] WSAStartup gagal.\n";
        return 1;
    }
#endif


    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        cout << "[X] Gagal membuat socket server.\n";
        return 1;
    }


    struct sockaddr_in address;
    int addrlen = sizeof(address);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(PORT);


    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        cout << "[X] Bind gagal. Port mungkin sedang digunakan program lain.\n";
        return 1;
    }


    if (listen(server_fd, 3) < 0) {
        cout << "[X] Listen gagal.\n";
        return 1;
    }

    while (true) {

#ifdef _WIN32
        int new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
#else
        int new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
#endif

        if (new_socket < 0) {
            cout << "[X] Gagal menerima koneksi klien.\n";
            continue;
        }

        cout << "\n[OK] KLIEN TERHUBUNG! Menerima data...\n";


        char buffer[4096] = {0};
#ifdef _WIN32
        recv(new_socket, buffer, 4096, 0);
#else
        read(new_socket, buffer, 4096);
#endif

        cout << "\n=== DATA JSON DITERIMA DARI KLIEN ===\n";
        cout << buffer << "\n";
        cout << "=====================================\n";
        cout << "Menunggu data berikutnya...\n";

#ifdef _WIN32
        closesocket(new_socket);
#else
        close(new_socket);
#endif
    }

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}