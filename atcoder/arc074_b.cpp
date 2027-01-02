#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    int M=3*N;
    vector<long long> a(M);
    for(int i=0;i<M;i++) scanf("%lld",&a[i]);
    vector<long long> L(M+1,0), R(M+1,0);
    {
        priority_queue<long long, vector<long long>, greater<long long>> pq;
        long long s=0;
        for(int i=0;i<M;i++){
            pq.push(a[i]); s+=a[i];
            if((int)pq.size()>N){ s-=pq.top(); pq.pop(); }
            if((int)pq.size()==N) L[i+1]=s;
        }
    }
    {
        priority_queue<long long> pq;
        long long s=0;
        for(int i=M-1;i>=0;i--){
            pq.push(a[i]); s+=a[i];
            if((int)pq.size()>N){ s-=pq.top(); pq.pop(); }
            if((int)pq.size()==N) R[i]=s;
        }
    }
    long long ans=LLONG_MIN;
    for(int i=N;i<=2*N;i++) ans=max(ans, L[i]-R[i]);
    printf("%lld\n", ans);
    return 0;
}
