#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    for (int w = 0; w < N; ++w) {
        long long sum = 0;
        for (int d = 0; d < 7; ++d) { long long a; cin >> a; sum += a; }
        if (w) cout << ' ';
        cout << sum;
    }
    cout << "\n";
    return 0;
}
