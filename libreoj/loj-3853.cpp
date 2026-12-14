#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    vector<int> id(256, -1);
    int K = 0;
    for (char ch : s) {
        unsigned char c = ch;
        if (id[c] == -1) id[c] = K++;
    }

    const long long MOD = 1000000007LL;
    const long long M1 = 1000000007LL;
    const long long M2 = 1000000009LL;
    const long long B = 131LL;

    vector<long long> w1(K), w2(K);
    long long pw1 = 1, pw2 = 1;
    for (int y = 0; y < K; ++y) {
        w1[y] = pw1;
        w2[y] = pw2;
        pw1 = pw1 * B % M1;
        pw2 = pw2 * B % M2;
    }

    long long sumW1 = 0, sumW2 = 0;
    for (int y = 1; y < K; ++y) {
        sumW1 = (sumW1 + w1[y]) % M1;
        sumW2 = (sumW2 + w2[y]) % M2;
    }

    map<pair<long long, long long>, long long> seen;
    seen[{0, 0}] = 1;

    vector<long long> cnt(K, 0);
    long long h1 = 0, h2 = 0;
    long long ans = 0;

    for (char ch : s) {
        int x = id[(unsigned char)ch];
        cnt[x]++;
        if (x == 0) {
            h1 = (h1 - sumW1 + M1) % M1;
            h2 = (h2 - sumW2 + M2) % M2;
        } else {
            h1 = (h1 + w1[x]) % M1;
            h2 = (h2 + w2[x]) % M2;
        }
        auto key = make_pair(h1, h2);
        ans = (ans + seen[key]) % MOD;
        seen[key]++;
    }

    cout << ans << '\n';
    return 0;
}
// Time: O(NK log N), Memory: O(N)
