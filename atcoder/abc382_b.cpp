#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, D;
    if (!(cin >> N >> D)) return 0;
    string S;
    cin >> S;
    for (int d = 0; d < D; ++d)
        for (int i = N - 1; i >= 0; --i)
            if (S[i] == '@') { S[i] = '.'; break; }
    cout << S << "\n";
    return 0;
}
