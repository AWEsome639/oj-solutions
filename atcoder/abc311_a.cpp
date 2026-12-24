#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    bool seen[3] = {false, false, false};
    for (int i = 0; i < N; ++i) {
        seen[S[i] - 'A'] = true;
        if (seen[0] && seen[1] && seen[2]) { cout << i + 1 << "\n"; return 0; }
    }
    return 0;
}
