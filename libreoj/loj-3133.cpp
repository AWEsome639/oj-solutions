#include <bits/stdc++.h>
using namespace std;

int N, M;

static long long encode(const vector<int>& s, const vector<int>& pos) {
    long long key = 0;
    for (int p : pos) key = key * 27 + s[p];
    return key;
}

int main() {
    scanf("%d %d", &N, &M);
    map<int, vector<vector<int>>> groups;
    for (int i = 0; i < N; i++) {
        char buf[10];
        scanf("%s", buf);
        vector<int> s(M);
        int mask = 0;
        for (int j = 0; j < M; j++) {
            if (buf[j] == '?') s[j] = 0;
            else { s[j] = buf[j] - 'a' + 1; mask |= 1 << j; }
        }
        groups[mask].push_back(s);
    }

    vector<int> masks;
    for (auto &kv : groups) masks.push_back(kv.first);

    long long ans = 0;
    for (int a = 0; a < (int)masks.size(); a++) {
        int ma = masks[a];
        auto &ga = groups[ma];
        if (ma == ma) {
            // same mask: group by full tuple
            unordered_map<long long, long long> freq;
            vector<int> all(M);
            for (int j = 0; j < M; j++) all[j] = j;
            for (auto &s : ga) {
                long long key = encode(s, all);
                freq[key]++;
            }
            for (auto &kv : freq) ans += kv.second * (kv.second - 1) / 2;
        }
        for (int b = a + 1; b < (int)masks.size(); b++) {
            int mb = masks[b];
            auto &gb = groups[mb];
            vector<int> inter;
            for (int j = 0; j < M; j++) if ((ma >> j) & 1) if ((mb >> j) & 1) inter.push_back(j);
            unordered_map<long long, long long> freq;
            for (auto &s : gb) freq[encode(s, inter)]++;
            for (auto &s : ga) ans += freq[encode(s, inter)];
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(N*2^M), Memory: O(N*M)
