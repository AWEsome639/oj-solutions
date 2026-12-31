#include <bits/stdc++.h>
using namespace std;

const int MAXV = 500000;
int seg[1 << 21];
int sz = 1;

void upd(int pos, int val){           // point chmax
    int p = pos + sz - 1;
    if(seg[p] >= val) return;
    seg[p] = val;
    for(p >>= 1; p >= 1; p >>= 1) seg[p] = max(seg[2 * p], seg[2 * p + 1]);
}
int qry(int l, int r){                // max on [l, r] inclusive
    int res = 0;
    l += sz - 1; r += sz - 1;
    while(l <= r){
        if(l & 1) res = max(res, seg[l++]);
        if(!(r & 1)) res = max(res, seg[r--]);
        l >>= 1; r >>= 1;
        if(l > r) break;
    }
    return res;
}

int main(){
    int N, D;
    if(!(cin >> N >> D)) return 0;
    vector<int> A(N);
    for(int i = 0; i < N; i++) cin >> A[i];
    while(sz < MAXV) sz <<= 1;
    int ans = 0;
    for(int i = 0; i < N; i++){
        int lo = max(1, A[i] - D), hi = min(MAXV, A[i] + D);
        int best = 1 + qry(lo, hi);
        upd(A[i], best);
        ans = max(ans, best);
    }
    cout << ans << "\n";
    return 0;
}
