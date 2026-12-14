#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<ll> a(n),b(n);
    ll ta=0,tb=0;
    for(int i=0;i<n;i++){ scanf("%lld",&a[i]); ta+=a[i]; }
    for(int i=0;i<n;i++){ scanf("%lld",&b[i]); tb+=b[i]; }
    int N=1<<n;
    // best[L] = minimize sum b over subset A with a(A) >= L
    // enumerate subsets, sort by a sum, suffix min of b sum
    vector<pair<ll,ll>> v;
    v.reserve(N);
    for(int m=0;m<N;m++){
        ll sa=0,sb=0;
        for(int i=0;i<n;i++) if(m>>i&1){ sa+=a[i]; sb+=b[i]; }
        v.push_back({sa,sb});
    }
    sort(v.begin(),v.end());
    int m=v.size();
    vector<ll> suf(m+1);
    suf[m]=LLONG_MAX;
    for(int i=m-1;i>=0;i--) suf[i]=min(suf[i+1],v[i].second);
    ll bestSum=LLONG_MAX,bestL=0,bestR=0;
    // candidate L = a(A)+1 clamped to ta, plus L=1
    vector<ll> cand;
    cand.push_back(1);
    for(int i=0;i<m;i++){
        ll L=v[i].first+1;
        if(L>ta) L=ta;
        cand.push_back(L);
    }
    sort(cand.begin(),cand.end());
    cand.erase(unique(cand.begin(),cand.end()),cand.end());
    for(ll L: cand){
        if(L<0) continue;
        if(L>ta) continue;
        // g(L) = min b(A') over a(A') >= L
        int lo=lower_bound(v.begin(),v.end(),make_pair(L,LLONG_MIN))-v.begin();
        ll g = (lo<m? suf[lo] : LLONG_MAX);
        ll R;
        if(g==LLONG_MAX) R=1; // no bad selection possible
        else R = tb+1-g;
        if(R<1) R=1;
        if(R>tb) continue; // cannot take that many from right
        if(L+R<bestSum){ bestSum=L+R; bestL=L; bestR=R; }
    }
    printf("%lld\n%lld\n",bestL,bestR);
    return 0;
}
