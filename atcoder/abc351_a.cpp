#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long sumA = 0, sumB = 0;
    for (int i = 0; i < 9; ++i) { long long x; if (!(cin >> x)) return 0; sumA += x; }
    for (int i = 0; i < 8; ++i) { long long x; cin >> x; sumB += x; }
    cout << (sumA - sumB + 1) << "\n";
    return 0;
}
