#include <bits/stdc++.h>
using namespace std;
static const int MAXS = 1000005;
static int len_[MAXS], link_[MAXS];
static int nxt_[MAXS][26];
static long long cnt_[MAXS];
char s[500005], t[500005];
int main() {
    if (scanf("%s", s) != 1) return 1;
    int N = (int)strlen(s);
    for (int i = 0; i < 26; i++) nxt_[0][i] = -1;
    len_[0] = 0; link_[0] = -1;
    int sz = 1, last = 0;
    for (int i = 0; i < N; i++) {
        int c = s[i] - 'a';
        int cur = sz++;
        for (int k = 0; k < 26; k++) nxt_[cur][k] = -1;
        len_[cur] = len_[last] + 1;
        cnt_[cur] = 1;
        int p = last;
        while (p != -1 && nxt_[p][c] == -1) { nxt_[p][c] = cur; p = link_[p]; }
        if (p == -1) link_[cur] = 0;
        else {
            int q = nxt_[p][c];
            if (len_[p] + 1 == len_[q]) link_[cur] = q;
            else {
                int cl = sz++;
                for (int k = 0; k < 26; k++) nxt_[cl][k] = nxt_[q][k];
                len_[cl] = len_[p] + 1;
                link_[cl] = link_[q];
                cnt_[cl] = 0;
                while (p != -1 && nxt_[p][c] == q) { nxt_[p][c] = cl; p = link_[p]; }
                link_[q] = cl;
                link_[cur] = cl;
            }
        }
        last = cur;
    }
    vector<int> bucket(N + 2, 0);
    for (int i = 0; i < sz; i++) bucket[len_[i]]++;
    for (int i = 1; i <= N; i++) bucket[i] += bucket[i - 1];
    vector<int> ord(sz);
    for (int i = sz - 1; i >= 0; i--) ord[--bucket[len_[i]]] = i;
    for (int k = sz - 1; k >= 0; k--) {
        int v = ord[k];
        if (link_[v] >= 0) cnt_[link_[v]] += cnt_[v];
    }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        scanf("%s", t);
        int L = (int)strlen(t);
        int st = 0;
        bool ok = true;
        for (int i = 0; i < L; i++) {
            int c = t[i] - 'a';
            if (st < 0 || nxt_[st][c] == -1) { ok = false; break; }
            st = nxt_[st][c];
        }
        printf("%lld\n", ok ? cnt_[st] : 0LL);
    }
    return 0;
}
