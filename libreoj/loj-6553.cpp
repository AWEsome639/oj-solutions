#include <bits/stdc++.h>
using namespace std;

const int MAXC = 100000;

int L;
vector<int> parent;
vector<pair<int,int>> covered[51];

int idx(int x, int y) { return (x - 1) * MAXC + (y - 1); }

int find(int a) {
    while (parent[a] != a) {
        parent[a] = parent[parent[a]];
        a = parent[a];
    }
    return a;
}

void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) parent[a] = b;
}

void addCell(int x, int y) {
    int id = idx(x, y);
    if (parent[id] != -1) return;
    parent[id] = id;
    if (x > 1 && parent[idx(x - 1, y)] != -1) unite(id, idx(x - 1, y));
    if (x < 50 && parent[idx(x + 1, y)] != -1) unite(id, idx(x + 1, y));
    if (y > 1 && parent[idx(x, y - 1)] != -1) unite(id, idx(x, y - 1));
    if (y < MAXC && parent[idx(x, y + 1)] != -1) unite(id, idx(x, y + 1));
}

void flood(int x1, int y1, int x2, int y2) {
    if (x1 > x2) swap(x1, x2);
    if (y1 > y2) swap(y1, y2);
    for (int x = x1; x <= x2; x++) {
        vector<pair<int,int>> pieces;
        pieces.push_back({y1, y2});
        for (auto &iv : covered[x]) {
            int cl = iv.first, cr = iv.second;
            vector<pair<int,int>> nxt;
            for (auto &p : pieces) {
                int pl = p.first, pr = p.second;
                if (cr < pl || cl > pr) {
                    nxt.push_back({pl, pr});
                } else {
                    if (pl < cl) nxt.push_back({pl, cl - 1});
                    if (pr > cr) nxt.push_back({cr + 1, pr});
                }
            }
            pieces = nxt;
        }
        for (auto &p : pieces)
            for (int y = p.first; y <= p.second; y++) addCell(x, y);

        covered[x].push_back({y1, y2});
        sort(covered[x].begin(), covered[x].end());
        vector<pair<int,int>> merged;
        for (auto &iv : covered[x]) {
            if (!merged.empty() && iv.first <= merged.back().second + 1)
                merged.back().second = max(merged.back().second, iv.second);
            else
                merged.push_back(iv);
        }
        covered[x].swap(merged);
    }
}

int main() {
    scanf("%d", &L);
    parent.assign(50 * MAXC, -1);
    for (int i = 0; i < L; i++) {
        int t, x1, y1, x2, y2;
        scanf("%d %d %d %d %d", &t, &x1, &y1, &x2, &y2);
        if (t == 0) {
            flood(x1, y1, x2, y2);
        } else {
            int a = idx(x1, y1), b = idx(x2, y2);
            if (parent[a] != -1 && parent[b] != -1 && find(a) == find(b))
                printf("1\n");
            else
                printf("0\n");
        }
    }
    return 0;
}
// Time: O(L * area + N*C*alpha), Memory: O(N*C)
