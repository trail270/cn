// dns
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int choice;
    string input;

    cout << "1. Domain Name to IP Address\n";
    cout << "2. IP Address to Domain Name\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {

        cout << "Enter Domain Name: ";
        cin >> input;

        hostent* host = gethostbyname(input.c_str());

        if (host != NULL) {
            cout << "IP Address: "
                 << inet_ntoa(*(in_addr*)host->h_addr)
                 << endl;
        }
        else {
            cout << "DNS Lookup Failed\n";
        }
    }
    else if (choice == 2) {

        cout << "Enter IP Address: ";
        cin >> input;

        unsigned long ip = inet_addr(input.c_str());

        hostent* host = gethostbyaddr(
            (char*)&ip, sizeof(ip), AF_INET
        );

        if (host != NULL) {
            cout << "Domain Name: "
                 << host->h_name << endl;
        }
        else {
            cout << "Reverse DNS Lookup Failed\n";
        }
    }
    else {
        cout << "Invalid Choice\n";
    }

    WSACleanup();
    return 0;
}
