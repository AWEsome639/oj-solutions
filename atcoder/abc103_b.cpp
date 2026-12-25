#include <bits/stdc++.h>
using namespace std;

int main() {
    string S, T;
    cin >> S >> T;
    int n = (int)S.size();
    for (int i = 0; i < n; i++) {
        string rotated = S.substr(n - i) + S.substr(0, n - i);
        if (rotated == T) {
            cout << "Yes\n";
            return 0;
        }
    }
    cout << "No\n";
    return 0;
}
