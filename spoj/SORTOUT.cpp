#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<string> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];
    sort(a.begin(), a.end());
    string out;
    for (int i = 0; i < Q; ++i) {
        string q;
        cin >> q;
        long long cnt = upper_bound(a.begin(), a.end(), q) - a.begin();
        out += to_string(cnt);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
