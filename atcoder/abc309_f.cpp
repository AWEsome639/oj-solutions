#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
vector<int> bit; // prefix min, 1-indexed, INF default
const int INF = INT_MAX;
void upd(int i, int v) {
    for (; i <= n; i += i & (-i)) bit[i] = min(bit[i], v);
}
int qry(int i) { // min over [1..i]
    int r = INF;
    for (; i > 0; i -= i & (-i)) r = min(r, bit[i]);
    return r;
}
int main(){
    int N;
    scanf("%d", &N);
    vector<array<ll,3>> box(N);
    for (int i = 0; i < N; i++) {
        ll h, w, d;
        scanf("%lld %lld %lld", &h, &w, &d);
        array<ll,3> t = {h, w, d};
        sort(t.begin(), t.end());
        box[i] = t;
    }
    sort(box.begin(), box.end(), [](const array<ll,3> &a, const array<ll,3> &b) {
        if (a[0] != b[0]) return a[0] < b[0];
        if (a[1] != b[1]) return a[1] < b[1];
        return a[2] < b[2];
    });
    vector<ll> ys;
    for (int i = 0; i < N; i++) ys.push_back(box[i][1]);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    n = (int)ys.size();
    bit.assign(n + 1, INF);
    bool ok = false;
    int i = 0;
    while (i < N && !ok) {
        int j = i;
        while (j < N && box[j][0] == box[i][0]) j++;
        // query phase
        for (int k = i; k < j; k++) {
            int rank = (int)(lower_bound(ys.begin(), ys.end(), box[k][1]) - ys.begin()) + 1;
            int best = qry(rank - 1);
            if (best < box[k][2]) { ok = true; break; }
        }
        if (ok) break;
        for (int k = i; k < j; k++) {
            int rank = (int)(lower_bound(ys.begin(), ys.end(), box[k][1]) - ys.begin()) + 1;
            upd(rank, (int)box[k][2]);
        }
        i = j;
    }
    printf("%s\n", ok ? "Yes" : "No");
    return 0;
}
