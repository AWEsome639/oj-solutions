#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    string s;
    cin >> n >> s;
    int o = 0, z = 0;
    for (char c : s) {
        if (c == 'n') o++;
        if (c == 'z') z++;
    }
    for (int i = 0; i < o; ++i) cout << "1 ";
    for (int i = 0; i < z; ++i) cout << "0 ";
    return 0;
}