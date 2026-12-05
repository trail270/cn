#include<iostream>
#include<winsock2.h>
#include<string>
#include<fstream>
using namespace std;

// Common Send Function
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

// Common Receive Function
string receiveData(SOCKET s){
    string result;
    char ch;

    while(recv(s, &ch, 1, 0)>0){
        if(ch == '\0') break;
        result += ch;
    }

    return result;
}

// File Sending Function
void sendFile(SOCKET s){

    string filename;

    cout << "Enter Filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if(!file){
        cout << "File Not Found" << endl;
        return;
    }

    // Calculate File Size
    file.seekg(0, ios::end);
    int size = file.tellg();
    file.seekg(0, ios::beg);

    sendData(s, "2");

    sendData(s, filename);
    sendData(s, to_string(size));

    char buffer[1024];

    while(file.read(buffer, sizeof(buffer))
          || file.gcount()>0){

        int bytes = file.gcount();
        int total = 0;

        while(total < bytes){

            int n = send(s, buffer+total,
                         bytes-total, 0);

            if(n <= 0) return;

            total += n;
        }
    }

    file.close();

    cout << receiveData(s) << endl;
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

    // Experiment Specific Part

    while(true){

        int choice;

        cout << "\n1. Say Hello";
        cout << "\n2. File Transfer";
        cout << "\n3. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        // Say Hello
        if(choice==1){

            sendData(s, "1");

            sendData(s, "Hello from Client");

            cout << "Server: "
                 << receiveData(s) << endl;
        }

        // File Transfer
        else if(choice==2){
            sendFile(s);
        }

        // Exit
        else if(choice==3){
            sendData(s, "3");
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

// Common Send Function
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

// Common Receive Function
string receiveData(SOCKET s){
    string result;
    char ch;

    while(recv(s, &ch, 1, 0)>0){
        if(ch == '\0') break;
        result += ch;
    }

    return result;
}

// File Receiving Function
void receiveFile(SOCKET s){

    string filename = receiveData(s);
    int size = stoi(receiveData(s));

    ofstream file("received_"+filename, ios::binary);

    char buffer[1024];
    int total = 0;

    while(total < size){

        int remaining = size-total;
        int limit = remaining<1024 ? remaining:1024;

        int n = recv(s, buffer, limit, 0);

        if(n <= 0) break;

        file.write(buffer, n);
        total += n;
    }

    file.close();

    if(total==size && file){
        cout << "File Received Successfully" << endl;
        sendData(s, "File Received Successfully");
    }
    else{
        sendData(s, "File Transfer Failed");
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

    // Experiment Specific Part

    while(true){

        string choice = receiveData(ns);

        if(choice=="3" || choice=="")
            break;

        // Say Hello
        if(choice=="1"){

            string msg = receiveData(ns);

            cout << "Client: " << msg << endl;

            sendData(ns, "Hello from Server");
        }

        // File Transfer
        else if(choice=="2"){
            receiveFile(ns);
        }
    }

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
