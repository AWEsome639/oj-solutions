#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<long long> d(M+2,0);
    long long tot=0;
    for(int i=0;i<N;i++){
        int l,r,s; scanf("%d %d %d",&l,&r,&s);
        tot+=s; d[l]+=s; d[r+1]-=s;
    }
    long long cur=0, mn=LLONG_MAX;
    for(int p=1;p<=M;p++){ cur+=d[p]; if(cur<mn) mn=cur; }
    printf("%lld\n", tot-mn);
    return 0;
}
