#include<iostream>
#include<winsock2.h>
#include<string>
#include<vector>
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

    sendData(s, to_string(n));

    vector<bool> acked(n, false);

    int base = 0;

    while(base < n){

        int end = min(base+w, n);
        int count = 0;

        // Send only unacknowledged frames
        for(int i=base; i<end; i++){
            if(!acked[i]){
                sendData(s, to_string(i));

                cout << "Sent Frame: "
                     << i << endl;

                count++;
            }
        }

        // Receive individual acknowledgements
        for(int i=0; i<count; i++){

            string rec = receiveData(s);

            if(rec==""){
                closesocket(s);
                WSACleanup();
                return 0;
            }

            if(rec=="NAK"){
                cout << "Frame Lost, Retransmission Required"
                     << endl;
            }
            else{
                int ack = stoi(rec);

                acked[ack] = true;

                cout << "Received ACK: "
                     << ack << endl;
            }
        }

        // Slide window over acknowledged frames
        while(base<n && acked[base]){
            base++;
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
#include<vector>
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

    int n = stoi(receiveData(ns));

    vector<bool> received(n, false);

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
            sendData(ns, "NAK");
            continue;
        }

        if(!received[frame]){
            received[frame] = true;

            cout << "Received Frame: "
                 << frame << endl;

            if(frame > expected)
                cout << "Buffered Frame: "
                     << frame << endl;
        }

        // Individual acknowledgement
        sendData(ns, to_string(frame));

        cout << "Sent ACK: " << frame << endl;

        // Deliver frames in order
        while(expected<n && received[expected]){
            cout << "Delivered Frame: "
                 << expected << endl;

            expected++;
        }
    }

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
