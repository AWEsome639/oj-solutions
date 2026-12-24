#include <bits/stdc++.h>
using namespace std;

// Shift each character of S by N positions in the alphabet
int main() {
    int N;
    string S;
    cin >> N >> S;
    for (char &c : S) {
        // 'A' is 65, so subtract 'A', add N, mod 26, then add 'A' back
        c = (char)('A' + (c - 'A' + N) % 26);
    }
    cout << S << endl;
    return 0;
}
