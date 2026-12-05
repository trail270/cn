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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    // Experiment Specific Part

    int n, seq = 0;

    cout << "Enter Number of Frames: ";
    cin >> n;

    for(int i=0; i<n; i++){
        string data;

        cout << "Enter Data: ";
        cin >> data;

        string frame = to_string(seq)+data;

        bool lost = false;

        while(true){
            sendData(s, frame);

            cout << "Sent Frame: " << seq << endl;

            string ack = receiveData(s);

            if(ack == "") {
                closesocket(s);
                WSACleanup();
                return 0;
            }

          
            if(i==1 && !lost){
                cout << "ACK Lost (Simulated)" << endl;
                cout << "Timeout! Retransmitting..."
                     << endl;

                lost = true;
                continue;
            }

            if(ack == "ACK"+to_string(seq)){
                cout << "Received " << ack << endl;

                seq = 1-seq;
                break;
            }
        }
    }

    sendData(s, "exit");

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

    while(true){
        string frame = receiveData(ns);

        if(frame=="exit" || frame=="")
            break;

        int seq = frame[0]-'0';
        string data = frame.substr(1);

        if(seq == expected){
            cout << "Received Frame: " << seq
                 << " Data: " << data << endl;

            expected = 1-expected;
        }
        else{
            cout << "Duplicate Frame Discarded"
                 << endl;
        }

        sendData(ns, "ACK"+to_string(seq));

        cout << "Sent ACK" << seq << endl;
    }

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
