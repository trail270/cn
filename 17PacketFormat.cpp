#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdint>
using namespace std;

vector<int> packet;

int read16(int p)
{
    return (packet[p] << 8) | packet[p + 1];
}

uint32_t read32(int p)
{
    return ((uint32_t)packet[p] << 24) |
           ((uint32_t)packet[p + 1] << 16) |
           ((uint32_t)packet[p + 2] << 8) |
           packet[p + 3];
}

void printMAC(int p)
{

    for (int i = 0; i < 6; i++)
    {

        cout << hex << setw(2) << setfill('0')
             << packet[p + i];

        if (i != 5)
            cout << ":";
    }

    cout << dec << endl;
}

void printIP(int p)
{

    for (int i = 0; i < 4; i++)
    {

        cout << packet[p + i];

        if (i != 3)
            cout << ".";
    }

    cout << endl;
}

void ethernet()
{

    cout << "\n--- Ethernet Header ---\n";

    cout << "Destination MAC: ";
    printMAC(0);

    cout << "Source MAC: ";
    printMAC(6);

    cout << "EtherType: 0x"
         << hex << read16(12) << dec << endl;

    cout << "Header Length: 14 bytes\n";
}

void ip(int p)
{

    cout << "\n--- IPv4 Header ---\n";

    cout << "Version: "
         << (packet[p] >> 4) << endl;

    cout << "Header Length: "
         << (packet[p] & 15) * 4 << " bytes\n";

    cout << "Total Length: "
         << read16(p + 2) << endl;

    cout << "Identification: "
         << read16(p + 4) << endl;

    cout << "Flags: "
         << (read16(p + 6) >> 13) << endl;

    cout << "Fragment Offset: "
         << (read16(p + 6) & 8191) << endl;

    cout << "TTL: "
         << packet[p + 8] << endl;

    cout << "Protocol: "
         << packet[p + 9] << endl;

    cout << "Checksum: "
         << read16(p + 10) << endl;

    cout << "Source IP: ";
    printIP(p + 12);

    cout << "Destination IP: ";
    printIP(p + 16);
}

void tcp(int p)
{

    cout << "\n--- TCP Header ---\n";

    cout << "Source Port: "
         << read16(p) << endl;

    cout << "Destination Port: "
         << read16(p + 2) << endl;

    cout << "Sequence Number: "
         << read32(p + 4) << endl;

    cout << "Acknowledgement Number: "
         << read32(p + 8) << endl;

    cout << "Header Length: "
         << (packet[p + 12] >> 4) * 4 << " bytes\n";

    int flags = packet[p + 13];

    cout << "Flags: ";

    if (flags & 1)
        cout << "FIN ";
    if (flags & 2)
        cout << "SYN ";
    if (flags & 4)
        cout << "RST ";
    if (flags & 8)
        cout << "PSH ";
    if (flags & 16)
        cout << "ACK ";
    if (flags & 32)
        cout << "URG ";
    if (flags & 64)
        cout << "ECE ";
    if (flags & 128)
        cout << "CWR ";

    cout << endl;

    cout << "Window Size: "
         << read16(p + 14) << endl;

    cout << "Checksum: "
         << read16(p + 16) << endl;

    cout << "Urgent Pointer: "
         << read16(p + 18) << endl;
}

void udp(int p)
{

    cout << "\n--- UDP Header ---\n";

    cout << "Source Port: "
         << read16(p) << endl;

    cout << "Destination Port: "
         << read16(p + 2) << endl;

    cout << "Length: "
         << read16(p + 4) << endl;

    cout << "Checksum: "
         << read16(p + 6) << endl;

    cout << "Header Length: 8 bytes\n";
}

int main()
{

    string data;

    cout << "Enter Hexadecimal Packet Data:\n";
    cin >> data;

    for (int i = 0; i + 1 < data.size(); i += 2)
    {

        int byte = stoi(data.substr(i, 2), 0, 16);

        packet.push_back(byte);
    }

    if (packet.size() < 14)
    {
        cout << "Invalid Ethernet Frame";
        return 0;
    }

    ethernet();

    if (read16(12) != 0x0800)
    {
        cout << "Not an IPv4 Packet";
        return 0;
    }

    if (packet.size() < 34)
    {
        cout << "Incomplete IP Header";
        return 0;
    }

    int p = 14;

    int ipLength = (packet[p] & 15) * 4;

    if (ipLength < 20 || packet.size() < p + ipLength)
    {
        cout << "Invalid IP Header";
        return 0;
    }

    ip(p);

    int protocol = packet[p + 9];

    if ((read16(p + 6) & 8191) != 0)
    {
        cout << "Non-initial IP Fragment";
        return 0;
    }

    p += ipLength;

    if (protocol == 6 && packet.size() >= p + 20)
    {
        tcp(p);
    }
    else if (protocol == 17 && packet.size() >= p + 8)
    {
        udp(p);
    }
    else
    {
        cout << "Other Protocol or Incomplete Header";
    }

    return 0;
}
