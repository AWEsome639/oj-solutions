#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD=1000000007LL;
static const int MAXN=1005;
static ll C[MAXN][MAXN];
static ll fact[MAXN], invfact[MAXN];
static ll modpow(ll a,ll e){ ll r=1; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; } return r; }
static ll combLarge(ll n, int k){
    if(k<0 || n<k) return 0;
    ll num=1;
    for(int i=0;i<k;i++) num = num * ((n - i) % MOD) % MOD;
    return num * invfact[k] % MOD;
}
int N,K;
vector<ll> h;
vector<ll> solveInterval(int l, int r, ll parentH){
    if(l>r) return vector<ll>{1};
    int m=l;
    for(int i=l+1;i<=r;i++) if(h[i]<h[m]) m=i;
    ll dh = h[m] - parentH;
    vector<ll> left = solveInterval(l, m-1, h[m]);
    vector<ll> right = solveInterval(m+1, r, h[m]);
    int cap=K;
    // convolution of left & right
    int sl=min((int)left.size()-1, cap), sr=min((int)right.size()-1, cap);
    vector<ll> merged(min(cap, sl+sr)+1, 0);
    for(int i=0;i<=sl;i++) if(left[i])
        for(int j=0;j<=sr && i+j<=cap;j++) if(right[j])
            merged[i+j] = (merged[i+j] + left[i]*right[j]) % MOD;
    int w = r-l+1;
    int ms = merged.size()-1;
    int maxT = min({K, w, (int)min<ll>(dh, K)});
    vector<ll> res(min(K, ms + maxT) + 1, 0);
    for(int j=0;j<=ms;j++){
        if(!merged[j]) continue;
        int lim = min(K-j, min(w-j, (int)min<ll>(dh, K)));
        ll combRow=1; // C(dh, 0)
        for(int t=0;t<=lim;t++){
            if(t>0){} // computed below
            ll ways = merged[j] * C[w-j][t] % MOD * combLarge(dh, t) % MOD * fact[t] % MOD;
            res[j+t] = (res[j+t] + ways) % MOD;
        }
    }
    return res;
}
int main(){
    for(int i=0;i<MAXN;i++){
        C[i][0]=C[i][i]=1;
        for(int j=1;j<i;j++) C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;
    }
    fact[0]=1;
    for(int i=1;i<MAXN;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[MAXN-1]=modpow(fact[MAXN-1], MOD-2);
    for(int i=MAXN-1;i>=1;i--) invfact[i-1]=invfact[i]*i%MOD;
    if(scanf("%d %d",&N,&K)!=2) return 0;
    h.resize(N);
    for(int i=0;i<N;i++) scanf("%lld",&h[i]);
    vector<ll> ans = solveInterval(0, N-1, 0);
    ll out = (K < (int)ans.size()) ? ans[K] : 0;
    printf("%lld\n", out);
    return 0;
}
