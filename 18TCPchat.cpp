
#include<iostream>
#include<winsock2.h>
#include<string>
#include<thread>
using namespace std;

void sendData(SOCKET s, string data){
    data += '\0';
    int total = 0;

    while(total < data.size()){
        int n = send(s, data.c_str()+total,
                     data.size()-total, 0);

        if(n <= 0) return;

        total += n;
    }
}

string receiveData(SOCKET s){
    string result;
    char ch;

    while(recv(s, &ch, 1, 0)>0){
        if(ch == '\0') break;
        result += ch;
    }

    return result;
}

void sendMessage(SOCKET s){

    string msg;

    while(true){

        getline(cin, msg);

        if(msg=="") continue;

        sendData(s, msg);

        if(msg=="exit"){
            shutdown(s, SD_BOTH);
            break;
        }
    }
}

void receiveMessage(SOCKET s){

    while(true){

        string msg = receiveData(s);

        if(msg=="exit" || msg==""){
            cout << "\nServer Disconnected" << endl;
            cout << "Type exit to close chat" << endl;
            shutdown(s, SD_BOTH);
            break;
        }

        cout << "\nServer: " << msg << endl;
    }
}

int main(){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    cout << "Client Activated.." << endl;
    cout << "Start Chatting (exit to stop)" << endl;


    thread t1(sendMessage, s);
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

void sendData(SOCKET s, string data){
    data += '\0';
    int total = 0;

    while(total < data.size()){
        int n = send(s, data.c_str()+total,
                     data.size()-total, 0);

        if(n <= 0) return;

        total += n;
    }
}

string receiveData(SOCKET s){
    string result;
    char ch;

    while(recv(s, &ch, 1, 0)>0){
        if(ch == '\0') break;
        result += ch;
    }

    return result;
}

void sendMessage(SOCKET s){

    string msg;

    while(true){

        getline(cin, msg);

        if(msg=="") continue;

        sendData(s, msg);

        if(msg=="exit"){
            shutdown(s, SD_BOTH);
            break;
        }
    }
}

void receiveMessage(SOCKET s){

    while(true){

        string msg = receiveData(s);

        if(msg=="exit" || msg==""){
            cout << "\nClient Disconnected" << endl;
            cout << "Type exit to close chat" << endl;
            shutdown(s, SD_BOTH);
            break;
        }

        cout << "\nClient: " << msg << endl;
    }
}

int main(){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Server Activated.." << endl;

    SOCKET ns = accept(s, NULL, NULL);

    cout << "Client Connected" << endl;
    cout << "Start Chatting (exit to stop)" << endl;

    // Experiment Specific Part

    thread t1(sendMessage, ns);
    thread t2(receiveMessage, ns);

    t1.join();
    t2.join();

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
