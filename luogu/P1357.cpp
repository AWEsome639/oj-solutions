#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
int m,k,full;
vector<int> masks;
vector<char> valid;
vector<vector<ll>> mul(const vector<vector<ll>>&A,const vector<vector<ll>>&B){
    int s=A.size();
    vector<vector<ll>> C(s, vector<ll>(s,0));
    for(int i=0;i<s;i++)for(int t=0;t<s;t++) if(A[i][t])
        for(int j=0;j<s;j++) C[i][j]=(C[i][j]+A[i][t]*B[t][j])%MOD;
    return C;
}
vector<vector<ll>> mpow(vector<vector<ll>> b,ll e){
    int s=b.size();
    vector<vector<ll>> r(s, vector<ll>(s,0));
    for(int i=0;i<s;i++) r[i][i]=1;
    while(e){ if(e&1) r=mul(r,b); b=mul(b,b); e>>=1; }
    return r;
}
int main(){
    ll n;
    if(scanf("%lld %d %d",&n,&m,&k)!=3)return 0;
    full=1<<m;
    valid.assign(full,0);
    for(int mask=0;mask<full;mask++){
        int c=__builtin_popcount((unsigned)mask);
        if(c<=k){ valid[mask]=1; masks.push_back(mask); }
    }
    int S=masks.size();
    // 位 0 = 最新；新状态 = (a<<1 | x) & (full-1)
    vector<vector<ll>> M(S, vector<ll>(S,0));
    for(int a=0;a<S;a++)for(int b=0;b<S;b++){
        if((masks[b]>>1) == (masks[a] & ((1<<(m-1))-1))) M[a][b]=1;
    }
    ll ans=0;
    ll e=n-m;
    vector<vector<ll>> P=mpow(M, e);
    for(int st=0;st<S;st++){
        int stTopBit = (masks[st]>>(m-1))&1;   // 第 1 格的符号（窗口中最旧）
        for(int b=0;b<S;b++){
            if(!P[st][b]) continue;
            int cross = __builtin_popcount((unsigned)(masks[b] & ((1<<(m-1))-1))) + stTopBit;
            if(cross<=k) ans=(ans+P[st][b])%MOD;
        }
    }
    printf("%lld\n", ans%MOD);
    return 0;
}
