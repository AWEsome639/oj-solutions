#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, T, P;
    if (!(cin >> N >> T >> P)) return 0;
    vector<int> d(N);
    for (int i = 0; i < N; ++i) { int L; cin >> L; d[i] = max(0, T - L); }
    nth_element(d.begin(), d.begin() + (P - 1), d.end());
    cout << d[P - 1] << "\n";
    return 0;
}
