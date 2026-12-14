#include <bits/stdc++.h>
using namespace std;

int n, q, bl;
vector<int> bit;

void modify(int x, int v) {
    for (; x <= n; x += x & -x) bit[x] += v;
}
int queryBit(int x) {
    int ret = 0;
    for (; x > 0; x -= x & -x) ret += bit[x];
    return ret;
}

vector<int> a;
struct Que {
    int m, k, id;
    bool operator<(const Que &b) const { return m < b.m; }
};
vector<Que> Q;
vector<int> ans;

const int M = 320;
vector<int> YT[M], TY[M];

void addVal(int va) {
    int x = va;
    // first tableau: rows are non-increasing
    for (int i = 1; i < bl; i++) {
        if (YT[i].empty() || YT[i].back() >= x) {
            YT[i].push_back(x);
            modify(i, 1);
            break;
        }
        int p = upper_bound(YT[i].begin(), YT[i].end(), x, greater<int>()) - YT[i].begin();
        swap(YT[i][p], x);
    }
    x = va;
    // transposed tableau: rows are increasing
    for (int i = 1; i < bl; i++) {
        if (TY[i].empty() || TY[i].back() < x) {
            TY[i].push_back(x);
            if ((int)TY[i].size() >= bl) modify((int)TY[i].size(), 1);
            break;
        }
        int p = lower_bound(TY[i].begin(), TY[i].end(), x) - TY[i].begin();
        swap(TY[i][p], x);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    a.assign(n+1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];
    Q.assign(q+1, Que());
    for (int i = 1; i <= q; i++) {
        cin >> Q[i].m >> Q[i].k;
        Q[i].id = i;
    }
    ans.assign(q+1, 0);
    bl = (int)sqrt((double)n) + 1;
    bit.assign(n+2, 0);

    sort(Q.begin()+1, Q.end());
    int cur = 0;
    for (int i = 1; i <= q; ) {
        int j = i;
        while (cur < Q[i].m) { cur++; addVal(a[cur]); }
        while (j <= q && Q[j].m == Q[i].m) j++;
        for (int k = i; k < j; k++) {
            int kk = Q[k].k;
            if (kk > n) kk = n;
            ans[Q[k].id] = queryBit(kk);
        }
        i = j;
    }
    for (int i = 1; i <= q; i++) cout << ans[i] << "\n";
    return 0;
}
