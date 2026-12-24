#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long maxA = LLONG_MIN, maxB = LLONG_MIN, x;
    for (int i = 0; i < N; ++i) { cin >> x; if (x > maxA) maxA = x; }
    for (int i = 0; i < N; ++i) { cin >> x; if (x > maxB) maxB = x; }
    cout << (maxA + maxB) << "\n";
    return 0;
}
