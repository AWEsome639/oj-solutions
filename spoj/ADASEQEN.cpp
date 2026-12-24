#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    string out;
    while (cin >> N >> M) {
        int price[26];
        for (int i = 0; i < 26; ++i) cin >> price[i];
        string s, t;
        cin >> s >> t;
        vector<int> prev(M + 1, 0), cur(M + 1, 0);
        for (int i = 1; i <= N; ++i) {
            cur[0] = 0;
            for (int j = 1; j <= M; ++j) {
                int best = prev[j] > cur[j - 1] ? prev[j] : cur[j - 1];
                if (s[i - 1] == t[j - 1]) {
                    int v = prev[j - 1] + price[s[i - 1] - 'a'];
                    if (v > best) best = v;
                }
                cur[j] = best;
            }
            swap(prev, cur);
        }
        out += to_string(prev[M]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
