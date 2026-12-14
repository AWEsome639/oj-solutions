#include <bits/stdc++.h>
using namespace std;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int main() {
    string start;
    if (!(cin >> start)) return 0;
    const string goal = "123804765";
    if (start == goal) {
        printf("0\n");
        return 0;
    }

    // Encode a 9-character board into an int (fixed width, leading zeros kept by decode).
    auto encode = [](const string &s) {
        int v = 0;
        for (int i = 0; i < 9; ++i) v = v * 10 + (s[i] - '0');
        return v;
    };
    auto decode = [](int v) {
        string s(9, '0');
        for (int i = 8; i >= 0; --i) {
            s[i] = char('0' + v % 10);
            v /= 10;
        }
        return s;
    };

    // For each cell, list the cells it can swap with.
    vector<vector<int>> adj(9);
    for (int p = 0; p < 9; ++p) {
        int x = p / 3, y = p % 3;
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx > 2 || ny < 0 || ny > 2) continue;
            adj[p].push_back(nx * 3 + ny);
        }
    }

    int st = encode(start), gt = encode(goal);

    // Plain BFS over the reachable states (at most 181440 of them).
    unordered_map<int, int> dist;
    dist.reserve(1 << 19);
    queue<int> q;
    dist[st] = 0;
    q.push(st);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        int d = dist[cur];
        string s = decode(cur);
        int z = 0;
        while (s[z] != '0') ++z;   // blank position
        for (int t : adj[z]) {
            string ns = s;
            swap(ns[z], ns[t]);
            int nv = encode(ns);
            if (dist.find(nv) != dist.end()) continue;
            if (nv == gt) {
                printf("%d\n", d + 1);
                return 0;
            }
            dist[nv] = d + 1;
            q.push(nv);
        }
    }

    printf("-1\n");   // unreachable states are excluded by the statement
    return 0;
}
