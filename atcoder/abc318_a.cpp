#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M, P;
    if (!(cin >> N >> M >> P)) return 0;
    if (M > N) cout << 0 << "\n";
    else cout << (N - M) / P + 1 << "\n";
    return 0;
}
