#include<iostream>
#include<winsock2.h>
#include<string>
#include<algorithm>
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

    int n, w;

    cout << "Enter Number of Frames: ";
    cin >> n;

    cout << "Enter Window Size: ";
    cin >> w;

    if(n<=0 || w<=0){
        closesocket(s);
        WSACleanup();
        return 0;
    }

    int base = 0;

    while(base < n){

        int end = min(base+w, n);

        // Send all frames in current window
        for(int i=base; i<end; i++){
            sendData(s, to_string(i));

            cout << "Sent Frame: " << i << endl;
        }

        int lastAck = base-1;

        // Receive acknowledgements
        for(int i=base; i<end; i++){

            string rec = receiveData(s);

            if(rec==""){
                closesocket(s);
                WSACleanup();
                return 0;
            }

            int ack = stoi(rec);

            cout << "Received ACK: " << ack << endl;

            lastAck = max(lastAck, ack);
        }

        // Slide window
        base = lastAck+1;

        if(base < end){
            cout << "Timeout (Simulated)" << endl;

            cout << "Go Back to Frame: "
                 << base << endl;
        }
    }

    sendData(s, "exit");

    cout << "All Frames Transmitted" << endl;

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

    int expected = 0;
    bool lost = false;

    while(true){
        string data = receiveData(ns);

        if(data=="exit" || data=="")
            break;

        int frame = stoi(data);

        // Simulate loss of Frame 2 once
        if(frame==2 && !lost){
            cout << "Frame 2 Lost" << endl;
            lost = true;
        }
        else if(frame == expected){
            cout << "Received Frame: "
                 << frame << endl;

            expected++;
        }
        else{
            cout << "Discarded Frame: "
                 << frame << endl;
        }

        // Cumulative acknowledgement
        sendData(ns, to_string(expected-1));

        cout << "Sent ACK: "
             << expected-1 << endl;
    }

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
