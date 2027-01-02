#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<long long> A(N+1),P(N+1,0);
    for(int i=1;i<=N;i++){ scanf("%lld",&A[i]); P[i]=P[i-1]+A[i]; }
    long long cnt=0;
    for(int j=1;j+K-1<=N;j++){ long long s=P[j+K-1]-P[j-1]; if(s<=0) cnt++; }
    printf("%lld\n",cnt);
    return 0;
}
