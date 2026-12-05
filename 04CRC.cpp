#include<iostream>
#include<winsock2.h>
#include<string>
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

// CRC Division
string CRC(string data, string gen){
    int n = gen.size();

    for(int i=0; i<=int(data.size())-n; i++){
        if(data[i]=='1'){
            for(int j=0; j<n; j++){
                data[i+j] =
                    (data[i+j]==gen[j]) ? '0':'1';
            }
        }
    }

    return data.substr(data.size()-n+1);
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


    string data, gen;

    cout << "Enter Binary Data: ";
    cin >> data;

    cout << "Enter Generator: ";
    cin >> gen;

    string temp = data + string(gen.size()-1,'0');

    string rem = CRC(temp, gen);

    string code = data + rem;

    cout << "CRC: " << rem << endl;
    cout << "Codeword: " << code << endl;

    string corrupted = code;

    int pos;
    cout << "Enter Error Position (0 for no error): ";
    cin >> pos;

    if(pos>=1 && pos<=code.size()){
        corrupted[pos-1] =
            (corrupted[pos-1]=='0') ? '1':'0';
    }

    sendData(s, gen);

    cout << "Sending: " << corrupted << endl;
    sendData(s, corrupted);

    while(true){
        string ack = receiveData(s);

        if(ack == "ACK"){
            cout << "Transmission Successful" << endl;
            break;
        }
        else if(ack == "NAK"){
            cout << "Error Detected, Retransmitting..."
                 << endl;

            sendData(s, code);
        }
        else{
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

// CRC Division
string CRC(string data, string gen){
    int n = gen.size();

    for(int i=0; i<=int(data.size())-n; i++){
        if(data[i]=='1'){
            for(int j=0; j<n; j++){
                data[i+j] =
                    (data[i+j]==gen[j]) ? '0':'1';
            }
        }
    }

    return data.substr(data.size()-n+1);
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

    string gen = receiveData(ns);

    while(true){
        string data = receiveData(ns);

        if(data == "") break;

        cout << "Received: " << data << endl;

        string rem = CRC(data, gen);

        cout << "Remainder: " << rem << endl;

        if(rem == string(gen.size()-1,'0')){
            cout << "No Error Detected" << endl;

            cout << "Original Data: "
                 << data.substr(0,data.size()-gen.size()+1)
                 << endl;

            sendData(ns, "ACK");
            break;
        }
        else{
            cout << "Error Detected" << endl;
            sendData(ns, "NAK");
        }
    }

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
