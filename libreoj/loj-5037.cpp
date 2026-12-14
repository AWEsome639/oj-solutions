#include <bits/stdc++.h>
using namespace std;

int n, k, m;
vector<int> w1, w2;
vector<vector<int>> p1, p2;

int main() {
    scanf("%d %d %d", &n, &k, &m);
    p1.assign(k + 1, {});
    p2.assign(k + 1, {});
    vector<pair<int,int>> pairs(m);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        pairs[i] = {a, b};
    }
    w1.resize(n); w2.resize(n);
    vector<int> c1(k + 1, 0), c2(k + 1, 0);
    for (int i = 0; i < n; i++) {
        scanf("%d", &w1[i]);
        p1[w1[i]].push_back(i);
        c1[w1[i]]++;
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &w2[i]);
        p2[w2[i]].push_back(i);
        c2[w2[i]]++;
    }
    for (int x = 1; x <= k; x++) {
        if (c1[x] != c2[x]) { printf("NIE\n"); return 0; }
    }
    for (auto pr : pairs) {
        int a = pr.first, b = pr.second;
        int ia = 0, ib = 0, ja = 0, jb = 0;
        int la = (int)p1[a].size(), lb = (int)p1[b].size();
        while (ia < la || ib < lb) {
            char s1, s2;
            if (ia < la && (ib >= lb || p1[a][ia] < p1[b][ib])) {
                s1 = 'a'; ia++;
            } else {
                s1 = 'b'; ib++;
            }
            if (ja < la && (jb >= lb || p2[a][ja] < p2[b][jb])) {
                s2 = 'a'; ja++;
            } else {
                s2 = 'b'; jb++;
            }
            if (s1 != s2) { printf("NIE\n"); return 0; }
        }
    }
    printf("TAK\n");
    return 0;
}
// Time: O(n + sum over mutex pairs of degree counts), Memory: O(n + k)
