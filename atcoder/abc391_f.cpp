#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<ll> A(N),B(N),C(N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    for(int i=0;i<N;i++) scanf("%lld",&B[i]);
    for(int i=0;i<N;i++) scanf("%lld",&C[i]);
    sort(A.rbegin(),A.rend()); sort(B.rbegin(),B.rend()); sort(C.rbegin(),C.rend());
    struct St{ ll v; int i,j,k; bool operator<(const St&o)const{ return v<o.v; } };
    priority_queue<St> pq;
    auto val=[&](int i,int j,int k)->ll{ return A[i]*B[j]+B[j]*C[k]+C[k]*A[i]; };
    unordered_set<long long> seen;
    auto key=[&](int i,int j,int k)->long long{ return ((long long)i*200001LL+j)*200001LL+k; };
    pq.push({val(0,0,0),0,0,0});
    seen.insert(key(0,0,0));
    ll ans=0;
    for(int cnt=0;cnt<K;cnt++){
        St cur=pq.top(); pq.pop();
        ans=cur.v;
        int i=cur.i,j=cur.j,k=cur.k;
        if(i+1<N){ long long kk=key(i+1,j,k); if(!seen.count(kk)){ seen.insert(kk); pq.push({val(i+1,j,k),i+1,j,k}); } }
        if(j+1<N){ long long kk=key(i,j+1,k); if(!seen.count(kk)){ seen.insert(kk); pq.push({val(i,j+1,k),i,j+1,k}); } }
        if(k+1<N){ long long kk=key(i,j,k+1); if(!seen.count(kk)){ seen.insert(kk); pq.push({val(i,j,k+1),i,j,k+1}); } }
    }
    printf("%lld\n",ans);
    return 0;
}
