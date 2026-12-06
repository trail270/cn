
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

void printWave(vector<int> v, string s, int parts = 1) {

    int width = 8 / parts;

    cout << "Bits  ";

    for (char bit : s)
        cout << "   " << bit << "    ";

    cout << endl;

    for (int level = 1; level >= -1; level--) {

        if (level == 1)  cout << " +V   ";
        if (level == 0)  cout << "  0   ";
        if (level == -1) cout << " -V   ";

        for (int i = 0; i < v.size(); i++) {

            if (i > 0 && v[i] != v[i-1] &&
                level >= min(v[i], v[i-1]) &&
                level <= max(v[i], v[i-1])) {

                if (level == v[i] || level == v[i-1])
                    cout << "+";
                else
                    cout << "|";
            }
            else {
                cout << (v[i] == level ? "-" : " ");
            }

            for (int j = 1; j < width; j++)
                cout << (v[i] == level ? "-" : " ");
        }

        cout << endl;
    }

    cout << endl;
}

int main() {

    string s;

    cout << "Enter binary data: ";
    cin >> s;

    for (char bit : s) {
        if (bit != '0' && bit != '1') {
            cout << "Invalid Binary Data";
            return 0;
        }
    }

    vector<int> u, p, n, b, r, m, d;

    int nrzi = -1;
    int ami = 1;
    int dm = 1;

    for (char bit : s) {

        u.push_back(bit == '1' ? 1 : 0);

        p.push_back(bit == '1' ? 1 : -1);

        if (bit == '1')
            nrzi = -nrzi;

        n.push_back(nrzi);

        if (bit == '1') {
            b.push_back(ami);
            ami = -ami;
        }
        else {
            b.push_back(0);
        }

        r.push_back(bit == '1' ? 1 : -1);
        r.push_back(0);

        m.push_back(bit == '0' ? 1 : -1);
        m.push_back(bit == '0' ? -1 : 1);

        if (bit == '0')
            dm = -dm;

        d.push_back(dm);

        dm = -dm;

        d.push_back(dm);
    }

    cout << "\n1. Unipolar NRZ:\n";
    printWave(u, s);

    cout << "\n2. Polar NRZ:\n";
    printWave(p, s);

    cout << "\n3. NRZ Inverted:\n";
    printWave(n, s);

    cout << "\n4. Bipolar AMI:\n";
    printWave(b, s);

    cout << "\n5. Bipolar RZ (Polar RZ):\n";
    printWave(r, s, 2);

    cout << "\n6. Manchester:\n";
    printWave(m, s, 2);

    cout << "\n7. Differential Manchester:\n";
    printWave(d, s, 2);

    return 0;
}
