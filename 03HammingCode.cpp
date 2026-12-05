#include<iostream>
#include<winsock2.h>
#include<string>
#include<bitset>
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

string generateHamming(string data){
    int m = data.size();
    int r = 0;

    while((1<<r) < m+r+1)
        r++;

    int n = m+r;
    string code(n, '0');

    int j = 0;

    for(int i=1; i<=n; i++){
        if((i & (i-1)) != 0){
            code[i-1] = data[j++];
        }
    }

    for(int p=1; p<=n; p*=2){
        int parity = 0;

        for(int i=1; i<=n; i++){
            if(i & p){
                parity ^= (code[i-1]-'0');
            }
        }

        code[p-1] = parity+'0';
    }

    return code;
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


    char ch = 'A';

    string data = bitset<8>(ch).to_string();

    cout << "ASCII Data: " << data << endl;

    string code = generateHamming(data);

    cout << "Hamming Code: " << code << endl;

    code[4] = (code[4]=='0') ? '1':'0';

    cout << "Sent Code: " << code << endl;

    sendData(s, code);

    string ans = receiveData(s);

    cout << "Corrected Code: " << ans << endl;

    string original;

    for(int i=1; i<=ans.size(); i++){
        if((i & (i-1)) != 0){
            original += ans[i-1];
        }
    }

    cout << "Original Data: " << original << endl;

    cout << "Character: "
         << char(bitset<8>(original).to_ulong())
         << endl;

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

string correctHamming(string data){
    int n = data.size();
    int error = 0;

    for(int p=1; p<=n; p*=2){
        int parity = 0;

        for(int i=1; i<=n; i++){
            if(i & p){
                parity ^= (data[i-1]-'0');
            }
        }

        if(parity != 0)
            error += p;
    }

    if(error == 0){
        cout << "No Error" << endl;
    }
    else if(error <= n){
        cout << "Error at position: "
             << error << endl;

        data[error-1] =
            (data[error-1]=='0') ? '1':'0';
    }
    else{
        cout << "Invalid error position" << endl;
    }

    return data;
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


    string data = receiveData(ns);

    cout << "Received: " << data << endl;

    string ans = correctHamming(data);

    cout << "Corrected: " << ans << endl;

    sendData(ns, ans);

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
