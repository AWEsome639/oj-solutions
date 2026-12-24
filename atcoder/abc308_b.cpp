#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> C(N), D(M);
    for (int i = 0; i < N; ++i) cin >> C[i];
    for (int i = 0; i < M; ++i) cin >> D[i];
    vector<long long> P(M + 1);
    for (int i = 0; i <= M; ++i) cin >> P[i];
    map<string, long long> price;
    for (int i = 0; i < M; ++i) price[D[i]] = P[i + 1];
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        auto it = price.find(C[i]);
        total += (it == price.end() ? P[0] : it->second);
    }
    cout << total << "\n";
    return 0;
}
