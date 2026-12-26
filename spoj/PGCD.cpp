#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    vector<pair<int,int>> qs(t);
    int N=0;
    for(int i=0;i<t;i++){
        int a,b; scanf("%d %d",&a,&b);
        qs[i]={a,b};
        N=max(N, min(a,b));
    }
    vector<signed char> mu(N+1,0);
    vector<bool> comp(N+1,false);
    vector<int> primes; primes.reserve(N/10);
    if(N>=1) mu[1]=1;
    for(int i=2;i<=N;i++){
        if(!comp[i]){ primes.push_back(i); mu[i]=-1; }
        for(int p: primes){
            long long v=1LL*i*p;
            if(v>N) break;
            comp[v]=true;
            if(i%p==0){ mu[v]=0; break; }
            else mu[v]=-mu[i];
        }
    }
    vector<int> g(N+1,0);
    for(int p: primes){
        int lim=N/p;
        for(int m=1;m<=lim;m++){
            g[p*m] += (int)mu[m];
        }
    }
    for(int k=1;k<=N;k++) g[k]+=g[k-1];
    for(auto &q: qs){
        int a=q.first, b=q.second;
        int n=min(a,b);
        ll ans=0;
        for(int l=1;l<=n;){
            int qa=a/l, qb=b/l;
            int r=min(a/qa, b/qb);
            if(r>n) r=n;
            ans += (ll)(g[r]-g[l-1]) * qa * qb;
            l=r+1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
