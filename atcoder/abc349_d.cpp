#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long L, R;
    cin >> L >> R;
    vector<pair<unsigned long long, unsigned long long>> ans;
    unsigned long long cur = L;
    while (cur < R) {
        unsigned long long len = 1;
        while (true) {
            unsigned long long next_len = len << 1;
            if (next_len == 0) break;
            if (cur % next_len != 0) break;
            if (cur + next_len > R) break;
            len = next_len;
        }
        ans.push_back({cur, cur + len});
        cur += len;
    }
    cout << ans.size() << "\n";
    for (auto &p : ans) {
        cout << p.first << " " << p.second << "\n";
    }
    return 0;
}
