#include<iostream>
#include<winsock2.h>
#include<string>
#include<thread>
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

void sendMessage(SOCKET s, sockaddr_in addr){

    string msg;

    while(getline(cin, msg)){

        if(msg=="") continue;

        sendData(s, msg, addr);

        if(msg=="exit")
            break;
    }
}

void receiveMessage(SOCKET s){

    sockaddr_in addr{};

    while(true){

        string msg = receiveData(s, addr);

        if(msg=="exit" || msg==""){
            cout << "Server Disconnected" << endl;
            cout << "Type exit to close chat" << endl;
            break;
        }

        cout << "\nServer: " << msg << endl;
    }
}

int main(){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send Initial Message
    sendData(s, "Hello", server);

    cout << "Start Chatting (exit to stop)" << endl;

    // Experiment Specific Part

    thread t1(sendMessage, s, server);
    thread t2(receiveMessage, s);

    t1.join();
    t2.join();

    closesocket(s);
    WSACleanup();

    return 0;
}


#include<iostream>
#include<winsock2.h>
#include<string>
#include<thread>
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

void sendMessage(SOCKET s, sockaddr_in addr){

    string msg;

    while(getline(cin, msg)){

        if(msg=="") continue;

        sendData(s, msg, addr);

        if(msg=="exit")
            break;
    }
}

void receiveMessage(SOCKET s){

    sockaddr_in addr{};

    while(true){

        string msg = receiveData(s, addr);

        if(msg=="exit" || msg==""){
            cout << "Client Disconnected" << endl;
            cout << "Type exit to close chat" << endl;
            break;
        }

        cout << "\nClient: " << msg << endl;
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

    cout << "Client: "
         << receiveData(s, client) << endl;

    cout << "Start Chatting (exit to stop)" << endl;


    thread t1(sendMessage, s, client);
    thread t2(receiveMessage, s);

t1.join();
t2.join();
   
    closesocket(s);
    WSACleanup();

    return 0;
}
