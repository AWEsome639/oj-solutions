#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        if (s.size() >= 2 && s.substr(s.size() - 2) == "po")
            cout << "FILIPINO\n";
        else if (s.size() >= 4 && (s.substr(s.size() - 4) == "desu" || s.substr(s.size() - 4) == "masu"))
            cout << "JAPANESE\n";
        else if (s.size() >= 5 && s.substr(s.size() - 5) == "mnida")
            cout << "KOREAN\n";
    }
    return 0;
}