#include<iostream>
#include<winsock2.h>
#include<string>
#include<fstream>
using namespace std;

void sendData(SOCKET s, string data, sockaddr_in &addr){

    sendto(s, data.c_str(), data.size(), 0,
           (sockaddr*)&addr, sizeof(addr));
}

string receiveData(SOCKET s, sockaddr_in &addr){

    char buffer[1024];
    int len = sizeof(addr);

    int n = recvfrom(s, buffer, sizeof(buffer), 0,
                     (sockaddr*)&addr, &len);

    if(n <= 0) return "";

    return string(buffer, n);
}

void sendFile(SOCKET s, int choice, sockaddr_in &server){

    string filename;

    cout << "Enter Filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if(!file){
        cout << "File Not Found" << endl;
        return;
    }

    file.seekg(0, ios::end);
    int size = file.tellg();
    file.seekg(0, ios::beg);

    sendData(s, to_string(choice), server);
    sendData(s, filename, server);
    sendData(s, to_string(size), server);

    char buffer[1024];

    while(file.read(buffer, sizeof(buffer))
          || file.gcount()>0){

        int bytes = file.gcount();

        sendto(s, buffer, bytes, 0,
               (sockaddr*)&server, sizeof(server));

        string ack = receiveData(s, server);

        if(ack!="ACK"){
            cout << "Transfer Failed" << endl;
            return;
        }
    }

    file.close();

    cout << receiveData(s, server) << endl;
}

int main(){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");


    while(true){

        int choice;

        cout << "\n1. Script File";
        cout << "\n2. Text File";
        cout << "\n3. Audio File";
        cout << "\n4. Video File";
        cout << "\n5. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        if(choice>=1 && choice<=4){
            sendFile(s, choice, server);
        }

        else if(choice==5){
            sendData(s, "5", server);
            break;
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}





#include<iostream>
#include<winsock2.h>
#include<string>
#include<fstream>
using namespace std;

void sendData(SOCKET s, string data, sockaddr_in &addr){

    sendto(s, data.c_str(), data.size(), 0,
           (sockaddr*)&addr, sizeof(addr));
}

string receiveData(SOCKET s, sockaddr_in &addr){

    char buffer[1024];
    int len = sizeof(addr);

    int n = recvfrom(s, buffer, sizeof(buffer), 0,
                     (sockaddr*)&addr, &len);

    if(n <= 0) return "";

    return string(buffer, n);
}

void receiveFile(SOCKET s, sockaddr_in &client){

    string filename = receiveData(s, client);
    int size = stoi(receiveData(s, client));

    ofstream file("received_"+filename, ios::binary);

    char buffer[1024];
    int total = 0;
    int len = sizeof(client);

    while(total < size){

        int n = recvfrom(s, buffer, sizeof(buffer), 0,
                         (sockaddr*)&client, &len);

        if(n <= 0) break;

        file.write(buffer, n);
        total += n;

        sendData(s, "ACK", client);
    }

    file.close();

    if(total==size && file){
        cout << filename << " Received Successfully"
             << endl;

        sendData(s, "File Received Successfully", client);
    }
    else{
        sendData(s, "File Transfer Failed", client);
    }
}

int main(){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "UDP Server Activated.." << endl;


    while(true){

        string choice = receiveData(s, client);

        if(choice=="5" || choice=="")
            break;

        if(choice=="1" || choice=="2" ||
           choice=="3" || choice=="4"){

            receiveFile(s, client);
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
