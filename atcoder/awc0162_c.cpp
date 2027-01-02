#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;
int main(){
    int N; ll D;
    if(scanf("%d %lld",&N,&D)!=2) return 0;
    vector<pair<ll,ll>> P(N);
    for(int i=0;i<N;i++) scanf("%lld %lld",&P[i].first,&P[i].second);
    sort(P.begin(), P.end());
    ll ans = INF;
    for(int i=0;i<N;i++) if(P[i].first >= D) ans = min(ans, P[i].second);
    int sz = 1; while(sz < N) sz <<= 1;
    vector<ll> seg(2*sz, INF);
    for(int i=0;i<N;i++) seg[sz+i] = P[i].second;
    for(int i=sz-1;i>=1;i--) seg[i] = min(seg[2*i], seg[2*i+1]);
    vector<ll> A(N);
    for(int i=0;i<N;i++) A[i] = P[i].first;
    for(int j=0;j<N;j++){
        ll need = D - A[j];
        int p = (int)(lower_bound(A.begin(), A.end(), need) - A.begin());
        if(p > j-1) continue;
        int L = p + sz, R = (j-1) + sz;
        ll mn = INF;
        while(L <= R){
            if(L&1) mn = min(mn, seg[L++]);
            if(!(R&1)) mn = min(mn, seg[R--]);
            L >>= 1; R >>= 1;
        }
        if(mn < INF) ans = min(ans, mn + P[j].second);
    }
    if(ans >= INF) printf("-1\n"); else printf("%lld\n", ans);
    return 0;
}
