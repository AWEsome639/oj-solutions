#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    cin.ignore();
    string s;
    getline(cin, s);
    int maxUpper = 0, currUpper = 0;
    for (char c : s) {
        if (c == ' ') {
            maxUpper = max(maxUpper, currUpper);
            currUpper = 0;
        } else {
            if (isupper(c)) currUpper++;
        }
    }
    maxUpper = max(maxUpper, currUpper);
    cout << maxUpper << endl;
    return 0;
}