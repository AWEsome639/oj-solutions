#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<int> offset(N + 2, 0), flat;
    flat.reserve(200005);
    for (int i = 1; i <= N; ++i) {
        offset[i] = (int)flat.size();
        int L;
        cin >> L;
        for (int j = 0; j < L; ++j) { int x; cin >> x; flat.push_back(x); }
    }
    offset[N + 1] = (int)flat.size();
    for (int k = 0; k < Q; ++k) {
        int s, t;
        cin >> s >> t;
        cout << flat[offset[s] + t - 1] << "\n";
    }
    return 0;
}
