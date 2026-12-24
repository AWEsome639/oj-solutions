#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long P, Q;
    if (!(cin >> N >> P >> Q)) return 0;
    long long minD = (1LL << 60);
    for (int i = 0; i < N; ++i) { long long d; cin >> d; minD = min(minD, d); }
    cout << min(P, Q + minD) << "\n";
    return 0;
}
