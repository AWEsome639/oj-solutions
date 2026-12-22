#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    string s;
    cin >> n >> s;
    string t;
    for (int i = 0, pos = 0, step = 1; pos < n; ++step) {
        t += s[pos];
        pos += step;
    }
    cout << t << endl;
    return 0;
}