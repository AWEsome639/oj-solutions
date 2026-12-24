#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    for (int i = 0; i + 2 < N; ++i) {
        if (S[i] == 'A' && S[i + 1] == 'B' && S[i + 2] == 'C') { cout << i + 1 << "\n"; return 0; }
    }
    cout << -1 << "\n";
    return 0;
}
