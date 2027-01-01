#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N,A,B;
    if(scanf("%d %d %d",&N,&A,&B)!=3) return 0;
    vector<ll> v(N);
    for(int i=0;i<N;i++) scanf("%lld",&v[i]);
    sort(v.begin(),v.end(),greater<ll>());
    int lim=N+2;
    vector<vector<unsigned long long>> C(lim, vector<unsigned long long>(lim,0));
    for(int i=0;i<lim;i++){ C[i][0]=1; for(int j=1;j<=i;j++) C[i][j]=C[i-1][j-1]+C[i-1][j]; }
    ll target=v[A-1];
    ll cntAll=0, cntIn=0;
    for(int i=0;i<N;i++) if(v[i]==target) cntAll++;
    for(int i=0;i<A;i++) if(v[i]==target) cntIn++;
    long long sum=0; for(int i=0;i<A;i++) sum+=v[i];
    double mean=(double)sum/(double)A;
    unsigned long long ways=0;
    bool allSame=true;
    for(int i=0;i<A;i++) if(v[i]!=v[0]) allSame=false;
    if(allSame){
        for(int k=A;k<=min(B,(int)cntAll);k++) ways+=C[cntAll][k];
    } else {
        ways=C[cntAll][cntIn];
    }
    printf("%.10f\n%llu\n",mean,(unsigned long long)ways);
    return 0;
}
