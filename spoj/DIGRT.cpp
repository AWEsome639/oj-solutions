#include <bits/stdc++.h>
using namespace std;

// Digital root counts
int main() {
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        for (int i = 1; i <= 9; ++i) {
            if (i > 1) cout << ' ';
            cout << (N + 9 - i) / 9;
        }
        cout << '\n';
    }
    return 0;
}
