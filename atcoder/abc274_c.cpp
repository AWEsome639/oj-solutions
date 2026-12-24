#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> depth(2 * N + 2, 0);
    for (int i = 1; i <= N; ++i) {
        int a;
        cin >> a;
        depth[2 * i] = depth[a] + 1;
        depth[2 * i + 1] = depth[a] + 1;
    }
    string out;
    for (int k = 1; k <= 2 * N + 1; ++k) { out += to_string(depth[k]); out += '\n'; }
    cout << out;
    return 0;
}
