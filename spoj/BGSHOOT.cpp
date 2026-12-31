#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<int> x(N), y(N), coords; coords.reserve(3*N+10);
    for(int i=0;i<N;i++){ scanf("%d %d",&x[i],&y[i]); coords.push_back(x[i]); coords.push_back(y[i]); }
    int Q; scanf("%d",&Q);
    vector<int> L(Q), R(Q);
    for(int i=0;i<Q;i++){ scanf("%d %d",&L[i],&R[i]); coords.push_back(L[i]); coords.push_back(R[i]); }
    sort(coords.begin(), coords.end()); coords.erase(unique(coords.begin(), coords.end()), coords.end());
    int K = coords.size();
    vector<int> diff(K+2, 0);
    for(int i=0;i<N;i++){
        int a = lower_bound(coords.begin(), coords.end(), x[i]) - coords.begin() + 1;
        int b = lower_bound(coords.begin(), coords.end(), y[i]) - coords.begin() + 1;
        diff[a] += 1; diff[b+1] -= 1;
    }
    vector<int> cov(K+1, 0);
    int cur = 0;
    for(int i=1;i<=K;i++){ cur += diff[i]; cov[i] = cur; }
    int sz = 1; while(sz < K) sz <<= 1;
    vector<int> seg(2*sz, 0);
    for(int i=0;i<K;i++) seg[sz+i] = cov[i+1];
    for(int i=sz-1;i>=1;i--) seg[i] = max(seg[2*i], seg[2*i+1]);
    for(int q=0;q<Q;q++){
        int l = lower_bound(coords.begin(), coords.end(), L[q]) - coords.begin();
        int r = lower_bound(coords.begin(), coords.end(), R[q]) - coords.begin();
        if(l > r) swap(l, r);
        int res = 0;
        int a = l + sz, b = r + sz + 1;
        while(a < b){
            if(a & 1) res = max(res, seg[a++]);
            if(b & 1) res = max(res, seg[--b]);
            a >>= 1; b >>= 1;
        }
        printf("%d\n", res);
    }
    return 0;
}
