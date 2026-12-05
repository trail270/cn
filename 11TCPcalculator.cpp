#include<iostream>
#include<winsock2.h>
#include<string>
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

        cout << "\n1. Arithmetic Calculator";
        cout << "\n2. Trigonometry Calculator";
        cout << "\n3. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if(choice<1 || choice>3)
            continue;

        sendData(s, to_string(choice));

        if(choice==3)
            break;

        // Arithmetic
        if(choice==1){

            double a,b;
            string op;

            cout << "Enter Two Numbers: ";
            cin >> a >> b;

            cout << "Enter Operator (+,-,*,/,%,^): ";
            cin >> op;

            sendData(s, to_string(a));
            sendData(s, to_string(b));
            sendData(s, op);
        }

        // Trigonometry
        else if(choice==2){

            double angle;
            string op;

            cout << "Enter Angle in Degrees: ";
            cin >> angle;

            cout << "Enter Function "
                 << "(sin,cos,tan,sec,cosec,cot): ";
            cin >> op;

            sendData(s, to_string(angle));
            sendData(s, op);
        }

        cout << "Result: "
             << receiveData(s) << endl;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

#include<iostream>
#include<winsock2.h>
#include<string>
#include<cmath>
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

// Arithmetic Calculator
string arithmetic(double a, double b, string op){

    if(op=="+") return to_string(a+b);

    if(op=="-") return to_string(a-b);

    if(op=="*") return to_string(a*b);

    if(op=="/"){
        if(b==0) return "Division by Zero";
        return to_string(a/b);
    }

    if(op=="%"){
        if(b==0) return "Division by Zero";
        return to_string(fmod(a,b));
    }

    if(op=="^") return to_string(pow(a,b));

    return "Invalid Operator";
}

// Trigonometry Calculator
string trigonometry(double angle, string op){

    // Convert Degree to Radian
    double x = angle * 3.141592653589793 / 180;

    if(op=="sin") return to_string(sin(x));

    if(op=="cos") return to_string(cos(x));

    if(op=="tan"){
        if(abs(cos(x))<1e-9) return "Undefined";
        return to_string(tan(x));
    }

    if(op=="sec"){
        if(abs(cos(x))<1e-9) return "Undefined";
        return to_string(1/cos(x));
    }

    if(op=="cosec"){
        if(abs(sin(x))<1e-9) return "Undefined";
        return to_string(1/sin(x));
    }

    if(op=="cot"){
        if(abs(sin(x))<1e-9) return "Undefined";
        return to_string(cos(x)/sin(x));
    }

    return "Invalid Operator";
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

        string ans;

        // Arithmetic
        if(choice=="1"){

            double a = stod(receiveData(ns));
            double b = stod(receiveData(ns));
            string op = receiveData(ns);

            ans = arithmetic(a,b,op);

            cout << a << " " << op << " " << b
                 << " = " << ans << endl;
        }

        // Trigonometry
        else if(choice=="2"){

            double angle = stod(receiveData(ns));
            string op = receiveData(ns);

            ans = trigonometry(angle,op);

            cout << op << "(" << angle << ")"
                 << " = " << ans << endl;
        }
        else{
            ans = "Invalid Choice";
        }

        sendData(ns, ans);
    }

    closesocket(ns);
    closesocket(s);
    WSACleanup();

    return 0;
}
