#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,K; scanf("%d %d",&N,&K);
        vector<long long> A(N),B(N);
        for(int i=0;i<N;i++) scanf("%lld",&A[i]);
        for(int i=0;i<N;i++) scanf("%lld",&B[i]);
        vector<int> idx(N); for(int i=0;i<N;i++) idx[i]=i;
        sort(idx.begin(),idx.end(),[&](int x,int y){return A[x]<A[y];});
        priority_queue<long long> pq; long long sum=0; long long ans=LLONG_MAX;
        for(int t=0;t<N;t++){
            int i=idx[t];
            if((int)pq.size()==K-1) ans=min(ans,A[i]*(sum+B[i]));
            pq.push(B[i]); sum+=B[i];
            if((int)pq.size()>K-1){ sum-=pq.top(); pq.pop(); }
        }
        printf("%lld\n",ans);
    }
    return 0;
}
