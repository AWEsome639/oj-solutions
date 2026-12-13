#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<long long> x(N), y(N);
    for (int i = 0; i < N; ++i) cin >> x[i] >> y[i];

    long double shoelace = 0;
    long long ph = 0, pv = 0;
    for (int i = 0; i < N; ++i) {
        int j = (i + 1) % N;
        shoelace += (long double)x[i] * y[j] - (long double)x[j] * y[i];
        if (y[i] == y[j]) ph += llabs(x[j] - x[i]);
        if (x[i] == x[j]) pv += llabs(y[j] - y[i]);
    }
    long double area = fabsl(shoelace) / 2.0L;
    long double H = area - (long double)ph / 2.0L;
    long double V = area - (long double)pv / 2.0L;
    long double ans = H + V;
    cout << fixed << setprecision(10) << (double)ans << '\n';
    return 0;
}
// Time: O(N), Memory: O(N)
