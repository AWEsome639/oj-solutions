#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long ans = 1;
    for (int k = 1; k <= N; ++k) ans *= k;
    cout << ans << "\n";
    return 0;
}
