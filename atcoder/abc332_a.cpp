#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long S, K;
    if (!(cin >> N >> S >> K)) return 0;
    long long total = 0;
    for (int i = 0; i < N; ++i) { long long P, Q; cin >> P >> Q; total += P * Q; }
    if (total < S) total += K;
    cout << total << "\n";
    return 0;
}
