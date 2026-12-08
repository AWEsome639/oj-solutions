#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

struct Rec {
    int l, r, val, tm;
};

static int n, m, ty;
static vector<vector<Rec> > und;

static long long segSum[2000005];
static int segTag[2000005]; /* -1 = no tag */

static void upd(int node, int l, int r, int ql, int qr, int x) {
    if (ql <= l && r <= qr) {
        segSum[node] = (long long)x * (r - l + 1);
        segTag[node] = x;
        return;
    }
    int mid = (l + r) >> 1;
    if (segTag[node] >= 0) {
        int t = segTag[node];
        segTag[node << 1] = t;
        segSum[node << 1] = (long long)t * (mid - l + 1);
        segTag[node << 1 | 1] = t;
        segSum[node << 1 | 1] = (long long)t * (r - mid);
        segTag[node] = -1;
    }
    if (ql <= mid) upd(node << 1, l, mid, ql, qr, x);
    if (qr > mid) upd(node << 1 | 1, mid + 1, r, ql, qr, x);
    segSum[node] = segSum[node << 1] + segSum[node << 1 | 1];
}

static long long qry(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segSum[node];
    if (segTag[node] >= 0) {
        int a = l > ql ? l : ql;
        int b = r < qr ? r : qr;
        return (long long)segTag[node] * (b - a + 1);
    }
    int mid = (l + r) >> 1;
    long long res = 0;
    if (ql <= mid) res += qry(node << 1, l, mid, ql, qr);
    if (qr > mid) res += qry(node << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

struct Node {
    int r, val, tm;
};

static map<int, Node> odt;

/* split: ensure a node starting exactly at pos exists; return it (or end) */
static map<int, Node>::iterator split(int pos) {
    if (pos > n) return odt.end();
    map<int, Node>::iterator it = odt.upper_bound(pos);
    --it;
    if (it->first == pos) return it;
    Node nd = it->second;
    it->second.r = pos - 1;
    Node nn;
    nn.r = nd.r;
    nn.val = nd.val;
    nn.tm = nd.tm;
    return odt.insert(it, make_pair(pos, nn));
}

int main() {
    if (scanf("%d %d %d", &n, &m, &ty) != 3) return 0;
    und.assign(m + 1, vector<Rec>());
    Node init;
    init.r = n;
    init.val = 0;
    init.tm = 0;
    odt[1] = init;

    long long lastans = 0;
    for (int t = 1; t <= m; t++) {
        int op;
        if (scanf("%d", &op) != 1) break;
        int l1 = 0, r1 = 0, x = 0;
        if (op == 1) {
            if (scanf("%d %d", &l1, &r1) != 2) break;
        } else if (op == 2) {
            if (scanf("%d", &l1) != 1) break;
        } else {
            if (scanf("%d %d %d", &l1, &r1, &x) != 3) break;
        }

        if (op == 1) {
            long long a = (l1 + lastans * ty) % n + 1;
            long long b = (r1 + lastans * ty) % n + 1;
            int l = (int)(a < b ? a : b);
            int r = (int)(a < b ? b : a);
            long long ans = qry(1, 1, n, l, r);
            printf("%lld\n", ans);
            lastans = ans;
        } else if (op == 2) {
            long long a = (l1 + lastans * ty) % n + 1;
            int p = (int)a;
            map<int, Node>::iterator it = odt.upper_bound(p);
            --it;
            int val = it->second.val;
            int tm = it->second.tm;
            if (val != 0) {
                int nv = 0, nt = 0;
                const vector<Rec> &v = und[tm];
                int lo = 0, hi = (int)v.size() - 1, idx = -1;
                while (lo <= hi) {
                    int mid = (lo + hi) >> 1;
                    if (v[mid].l <= p) {
                        idx = mid;
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                if (idx >= 0 && v[idx].r >= p) {
                    nv = v[idx].val;
                    nt = v[idx].tm;
                }
                map<int, Node>::iterator itp = split(p);
                map<int, Node>::iterator itq = split(p + 1);
                odt.erase(itp, itq);
                Node nn;
                nn.r = p;
                nn.val = nv;
                nn.tm = nt;
                map<int, Node>::iterator ins = odt.insert(itq, make_pair(p, nn));
                if (ins != odt.begin()) {
                    map<int, Node>::iterator pre = ins;
                    --pre;
                    if (pre->second.val == ins->second.val && pre->second.tm == ins->second.tm) {
                        pre->second.r = ins->second.r;
                        odt.erase(ins);
                        ins = pre;
                    }
                }
                map<int, Node>::iterator nx = ins;
                ++nx;
                if (nx != odt.end() && nx->second.val == ins->second.val &&
                    nx->second.tm == ins->second.tm) {
                    ins->second.r = nx->second.r;
                    odt.erase(nx);
                }
                upd(1, 1, n, p, p, nv);
            }
        } else {
            long long a = (l1 + lastans * ty) % n + 1;
            long long b = (r1 + lastans * ty) % n + 1;
            int l = (int)(a < b ? a : b);
            int r = (int)(a < b ? b : a);
            map<int, Node>::iterator itr = split(r + 1);
            map<int, Node>::iterator itl = split(l);
            vector<Rec> &v = und[t];
            for (map<int, Node>::iterator it = itl; it != itr; ++it) {
                Rec rr;
                rr.l = it->first;
                rr.r = it->second.r;
                rr.val = it->second.val;
                rr.tm = it->second.tm;
                v.push_back(rr);
            }
            odt.erase(itl, itr);
            Node nn;
            nn.r = r;
            nn.val = x;
            nn.tm = t;
            odt.insert(itr, make_pair(l, nn));
            upd(1, 1, n, l, r, x);
        }
    }
    return 0;
}
