#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    vector<string> top(S.begin(), S.begin() + K);
    sort(top.begin(), top.end());
    for (int i = 0; i < K; ++i) cout << top[i] << "\n";
    return 0;
}
