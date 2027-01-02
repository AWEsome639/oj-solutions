#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<long long> S(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&S[i]);
    long long cnt=0;
    for(int i=1;i<=N;i++) if(i!=K && S[i]<S[K]) cnt++;
    printf("%lld\n",cnt);
    return 0;
}
