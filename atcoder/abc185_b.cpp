#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N, T;
    int M;
    cin >> N >> M >> T;
    vector<pair<long long,long long>> cafe(M);
    for (int i = 0; i < M; ++i) cin >> cafe[i].first >> cafe[i].second;
    long long battery = N, prev = 0;
    bool ok = true;
    for (int i = 0; i < M; ++i) {
        long long A = cafe[i].first, B = cafe[i].second;
        battery -= (A - prev);
        if (battery <= 0) { ok = false; break; }
        battery = min(N, battery + (B - A));
        prev = B;
    }
    if (ok) {
        battery -= (T - prev);
        if (battery <= 0) ok = false;
    }
    cout << (ok ? "Yes" : "No") << endl;
    return 0;
}
