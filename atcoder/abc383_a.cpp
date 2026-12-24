#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long water = 0, prev = 0;
    for (int i = 0; i < N; ++i) {
        long long T, V;
        cin >> T >> V;
        long long dt = T - prev;
        water -= dt;
        if (water < 0) water = 0;
        water += V;
        prev = T;
    }
    cout << water << "\n";
    return 0;
}
