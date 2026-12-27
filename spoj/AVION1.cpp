#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    bool found = false;
    for (int i = 1; i <= 5; ++i) {
        cin >> s;
        if (s.find("FBI") != string::npos) {
            cout << i << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "HE GOT AWAY!\n";
    }
    return 0;
}
