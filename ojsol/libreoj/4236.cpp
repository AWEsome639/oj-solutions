#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<int> c(n);
    for (int i = 0; i < n; ++i) cin >> c[i];

    if (k >= m) {
        vector<bool> seen(m + 1, false);
        int uniq = 0;
        for (int x : c) if (!seen[x]) { seen[x] = true; ++uniq; }
        cout << uniq << '\n';
        return 0;
    }

    vector<int> nxt(n, n);
    vector<int> last(m + 1, n);
    for (int i = n - 1; i >= 0; --i) {
        nxt[i] = last[c[i]];
        last[c[i]] = i;
    }

    unordered_map<int, int> cur;
    priority_queue<pair<int, int>> pq;
    long long clean = 0;

    for (int i = 0; i < n; ++i) {
        int f = c[i];
        if (cur.count(f)) {
            cur[f] = nxt[i];
            pq.push({nxt[i], f});
            continue;
        }
        ++clean;
        if ((int)cur.size() < k) {
            cur[f] = nxt[i];
            pq.push({nxt[i], f});
        } else {
            while (!pq.empty()) {
                int pos = pq.top().first, v = pq.top().second;
                auto it = cur.find(v);
                if (it == cur.end() || it->second != pos) { pq.pop(); continue; }
                cur.erase(it);
                pq.pop();
                break;
            }
            cur[f] = nxt[i];
            pq.push({nxt[i], f});
        }
    }

    cout << clean << '\n';
    return 0;
}
