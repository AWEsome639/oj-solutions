#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q, K;
    string out;
    while (cin >> Q >> K) {
        unordered_map<string, long long> mp;
        mp.reserve((size_t)Q * 2 + 10);
        for (int i = 0; i < Q; ++i) {
            string name;
            long long e;
            cin >> name >> e;
            mp[name] += e;
        }
        vector<long long> vals;
        vals.reserve(mp.size());
        for (auto &p : mp) vals.push_back(p.second);
        sort(vals.begin(), vals.end(), greater<long long>());
        long long spared = 0;
        int take = min((int)vals.size(), K);
        for (int i = 0; i < take; ++i) spared += vals[i];
        out += to_string(spared);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
