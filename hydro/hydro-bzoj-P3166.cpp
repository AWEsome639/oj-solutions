#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int BITS = 30;
static const int MAXNODE = MAXN * (BITS + 2);

static int n;
static int a[MAXN];
static int ch[MAXNODE][2];
static int cnt[MAXNODE];
static int tot;
static int rootv[MAXN];

static int newNode(int c0, int c1, int cc) {
    ++tot;
    ch[tot][0] = c0;
    ch[tot][1] = c1;
    cnt[tot] = cc;
    return tot;
}

static int insertVer(int prev, int val) {
    int cur = newNode(ch[prev][0], ch[prev][1], cnt[prev] + 1);
    int res = cur;
    for (int b = BITS - 1; b >= 0; --b) {
        int d = (val >> b) & 1;
        int oldSon = ch[prev][d];
        int nw = newNode(ch[oldSon][0], ch[oldSon][1], cnt[oldSon] + 1);
        ch[cur][d] = nw;
        prev = oldSon;
        cur = nw;
    }
    return res;
}

static int queryMaxXor(int rl, int rr, int val) {
    int u = rootv[rr];
    int v = rootv[rl - 1];
    int res = 0;
    for (int b = BITS - 1; b >= 0; --b) {
        int d = (val >> b) & 1;
        int want = d ^ 1;
        int cu = ch[u][want];
        int cv = ch[v][want];
        if (cnt[cu] - cnt[cv] > 0) {
            res |= (1 << b);
            u = cu;
            v = cv;
        } else {
            u = ch[u][d];
            v = ch[v][d];
        }
    }
    return res;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    if (n < 2) {
        printf("0\n");
        return 0;
    }

    vector<int> ord(n);
    for (int i = 0; i < n; ++i) ord[i] = i + 1;
    sort(ord.begin(), ord.end(), [](int x, int y) { return a[x] > a[y]; });

    vector<int> L1(n + 1, 0), L2(n + 1, 0), R1(n + 1, 0), R2(n + 1, 0);
    set<int> S;
    for (int idx = 0; idx < n; ++idx) {
        int i = ord[idx];
        set<int>::iterator it = S.lower_bound(i);
        if (it != S.end()) {
            R1[i] = *it;
            set<int>::iterator it2 = it;
            ++it2;
            if (it2 != S.end()) R2[i] = *it2;
        }
        if (it != S.begin()) {
            set<int>::iterator itp = it;
            --itp;
            L1[i] = *itp;
            if (itp != S.begin()) {
                --itp;
                L2[i] = *itp;
            }
        }
        S.insert(i);
    }

    rootv[0] = 0;
    tot = 0;
    for (int i = 1; i <= n; ++i) rootv[i] = insertVer(rootv[i - 1], a[i]);

    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (L1[i]) {
            int l = L2[i] ? L2[i] + 1 : 1;
            int r = R1[i] ? R1[i] - 1 : n;
            ans = max(ans, queryMaxXor(l, r, a[i]));
        }
        if (R1[i]) {
            int l = L1[i] ? L1[i] + 1 : 1;
            int r = R2[i] ? R2[i] - 1 : n;
            ans = max(ans, queryMaxXor(l, r, a[i]));
        }
    }
    printf("%d\n", ans);
    return 0;
}
