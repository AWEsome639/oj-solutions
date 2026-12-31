#include <bits/stdc++.h>
using namespace std;
long long A[200005];
int vis[200005]; long long sumAt[200005];
int main(){
    long long N,K; scanf("%lld %lld",&N,&K);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    for(int i=0;i<N;i++) vis[i]=-1;
    long long x=0, step=0;
    while(step<K){
        int p=x%N;
        if(vis[p]>=0){
            long long cycLen=step-vis[p];
            long long cycSum=x-sumAt[p];
            long long times=(K-step)/cycLen;
            if(times>0){ x+=times*cycSum; step+=times*cycLen; vis[p]=-1; continue; }
        }
        vis[p]=step; sumAt[p]=x;
        x+=A[p]; step++;
    }
    printf("%lld\n",x);
    return 0;
}
