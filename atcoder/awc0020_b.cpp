#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; long long S;
    if(scanf("%d %d %lld",&N,&M,&S)!=3) return 0;
    vector<long long> D(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&D[i]);
    vector<long long> rec(N+1,0);
    for(int j=0;j<M;j++){ int p; long long r; scanf("%d %lld",&p,&r); rec[p]+=r; }
    bool ex=false; long long st=S;
    for(int i=1;i<=N;i++){
        st -= (ex?2*D[i]:D[i]);
        if(!ex && st<=0) ex=true;
        st += rec[i];
    }
    printf("%lld\n",st);
    return 0;
}
