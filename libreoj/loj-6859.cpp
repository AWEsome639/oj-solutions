#include <bits/stdc++.h>
using namespace std;

struct Tablet {
    int id;
    long long bal;
    long long mn;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    if (!(cin >> n)) return 0;
    vector<Tablet> pos, neg;
    long long total = 0;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        long long bal = 0, mn = 0;
        for (char c : s) {
            if (c == '(') bal++;
            else bal--;
            if (bal < mn) mn = bal;
        }
        total += bal;
        if (bal >= 0) pos.push_back({i, bal, mn});
        else neg.push_back({i, bal, mn});
    }
    if (total != 0) {
        cout << "impossible\n";
        return 0;
    }
    sort(pos.begin(), pos.end(), [](const Tablet &a, const Tablet &b) {
        // Non-negative-balance strings: put the shallowest minimum prefix first
        // (largest mn first); their balance only increases afterwards.
        return a.mn > b.mn;
    });
    sort(neg.begin(), neg.end(), [](const Tablet &a, const Tablet &b) {
        // Negative-balance strings: look from the end; sort by (bal - mn) descending.
        return (a.bal - a.mn) > (b.bal - b.mn);
    });
    vector<int> order;
    for (auto &t : pos) order.push_back(t.id);
    for (auto &t : neg) order.push_back(t.id);

    long long cur = 0;
    bool ok = true;
    for (auto &t : pos) {
        if (cur + t.mn < 0) { ok = false; break; }
        cur += t.bal;
    }
    for (auto &t : neg) {
        if (cur + t.mn < 0) { ok = false; break; }
        cur += t.bal;
    }
    if (!ok || cur != 0) {
        cout << "impossible\n";
        return 0;
    }
    for (int idx : order) cout << idx << "\n";
    return 0;
}
// Time: O(total chars + n log n), Memory: O(n)
