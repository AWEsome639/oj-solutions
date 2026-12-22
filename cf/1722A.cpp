#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; string s;
        cin >> n >> s;
        if (n != 5) { cout << "NO\n"; continue; }
        string temp = s;
        sort(temp.begin(), temp.end());
        if (temp == "Timru") cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}