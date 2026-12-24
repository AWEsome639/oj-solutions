#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N);
    long long mn = (1LL << 60), sumA = 0;
    for (int i = 0; i < N; ++i) { cin >> A[i]; mn = min(mn, A[i]); sumA += A[i]; }
    // Under the uniqueness guarantee the original run is mn, mn+1, ..., mn+N
    long long total = 0;
    for (int k = 0; k <= N; ++k) total += mn + k;
    cout << total - sumA << "\n";
    return 0;
}
