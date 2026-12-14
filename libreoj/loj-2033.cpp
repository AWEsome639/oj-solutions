#include <bits/stdc++.h>
using namespace std;

/* Suffix automaton built online.  Appending one character creates at most one
   new state, and the number of new distinct substrings equals
   len[cur] - len[link[cur]].  Keep the running total. */

struct SMA {
    vector<map<int, int> > go;
    vector<int> link, len;
    int last;
    long long total;
    SMA(int n) {
        go.reserve(2 * n + 5);
        link.reserve(2 * n + 5);
        len.reserve(2 * n + 5);
        go.push_back(map<int, int>());
        link.push_back(-1);
        len.push_back(0);
        last = 0;
        total = 0;
    }
    void extend(int c) {
        int cur = (int)go.size();
        go.push_back(map<int, int>());
        link.push_back(0);
        len.push_back(len[last] + 1);
        int p = last;
        while (p != -1 && !go[p].count(c)) {
            go[p][c] = cur;
            p = link[p];
        }
        if (p == -1) {
            link[cur] = 0;
        } else {
            int q = go[p][c];
            if (len[p] + 1 == len[q]) {
                link[cur] = q;
            } else {
                int clone = (int)go.size();
                go.push_back(go[q]);
                link.push_back(link[q]);
                len.push_back(len[p] + 1);
                while (p != -1 && go[p].count(c) && go[p][c] == q) {
                    go[p][c] = clone;
                    p = link[p];
                }
                link[q] = clone;
                link[cur] = clone;
            }
        }
        last = cur;
        total += (long long)len[cur] - len[link[cur]];
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    SMA sam(n > 0 ? n : 1);
    for (int i = 0; i < n; ++i) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        sam.extend(x);
        printf("%lld\n", sam.total);
    }
    return 0;
}
