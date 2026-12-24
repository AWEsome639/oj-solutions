#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long X;
    int K;
    if (!(cin >> X >> K)) return 0;
    long long unit = 1;
    for (int i = 0; i < K; ++i) {
        unit *= 10;
        X = ((X + unit / 2) / unit) * unit;
    }
    cout << X << "\n";
    return 0;
}
