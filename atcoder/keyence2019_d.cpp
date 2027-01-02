#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    int maxv=N*M;
    vector<int> A(N),B(M);
    vector<int> ca(maxv+2,0), cb(maxv+2,0);
    for(int i=0;i<N;i++){ scanf("%d",&A[i]); ca[min(A[i],maxv)]++; }
    for(int j=0;j<M;j++){ scanf("%d",&B[j]); cb[min(B[j],maxv)]++; }
    const long long MOD=1000000007LL;
    long long ans=1, Ra=0, Cb=0;
    for(int t=maxv;t>=1;t--){
        long long r=ca[t], c=cb[t], ways=0;
        if(r>1||c>1){ ans=0; break; }
        if(r==1&&c==1) ways=1;
        else if(r==1) ways=Cb;
        else if(c==1) ways=Ra;
        else ways = Ra*Cb - (long long)(maxv-t);
        if(ways<=0){ ans=0; break; }
        ans = ans%MOD * (ways%MOD) %MOD;
        Ra += r; Cb += c;
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
