#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> damage;
vector<int> seen;
vector<int> que;
int token = 0;

bool reachable(int limit) {
    ++token;
    int head = 0, tail = 0;
    int total = n * m;
    int lastRowStart = (n - 1) * m;

    // All rooms in the first row are entrances.
    for (int j = 0; j < m; ++j) {
        int id = j;
        if (damage[id] <= limit && seen[id] != token) {
            seen[id] = token;
            que[tail++] = id;
        }
    }

    while (head < tail) {
        int id = que[head++];

        if (id >= lastRowStart) {
            return true;
        }

        int col = id % m;

        // Up
        if (id >= m) {
            int nxt = id - m;
            if (damage[nxt] <= limit && seen[nxt] != token) {
                seen[nxt] = token;
                que[tail++] = nxt;
            }
        }

        // Down
        if (id + m < total) {
            int nxt = id + m;
            if (damage[nxt] <= limit && seen[nxt] != token) {
                seen[nxt] = token;
                que[tail++] = nxt;
            }
        }

        // Left
        if (col > 0) {
            int nxt = id - 1;
            if (damage[nxt] <= limit && seen[nxt] != token) {
                seen[nxt] = token;
                que[tail++] = nxt;
            }
        }

        // Right
        if (col + 1 < m) {
            int nxt = id + 1;
            if (damage[nxt] <= limit && seen[nxt] != token) {
                seen[nxt] = token;
                que[tail++] = nxt;
            }
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    int total = n * m;
    damage.resize(total);
    seen.assign(total, 0);
    que.resize(total);

    int maxDamage = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int id = i * m + j;
            cin >> damage[id];
            if (damage[id] > maxDamage) {
                maxDamage = damage[id];
            }
        }
    }

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    int low = 0, high = maxDamage;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (reachable(mid)) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    cout << low << '\n';
    return 0;
}
