#include <bits/stdc++.h>
using namespace std;

// Tallest Cow: for each visible pair (a < b), cows strictly between are 1 shorter.
// Difference array: diff[a+1]--, diff[b]++ ; dedupe pairs.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, P, H, M;
    if (!(cin >> N >> P >> H >> M)) return 0;
    vector<int> diff(N + 3, 0);
    set<pair<int,int>> seen;
    for (int k = 0; k < M; ++k) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        if (a == b) continue;
        if (seen.count({a, b})) continue;
        seen.insert({a, b});
        diff[a + 1] -= 1;
        diff[b] += 1;
    }
    int cur = 0;
    for (int i = 1; i <= N; ++i) {
        cur += diff[i];
        cout << H + cur << '\n';
    }
    return 0;
}
