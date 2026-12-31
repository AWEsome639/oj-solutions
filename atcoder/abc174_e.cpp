#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 1;
    vector<long long> A(N);
    long long mx=0;
    for(int i=0;i<N;i++){scanf("%lld",&A[i]); mx=max(mx,A[i]);}
    long long lo=1,hi=mx,ans=mx;
    while(lo<=hi){
        long long mid=(lo+hi)/2;
        long long cuts=0; bool ok=true;
        for(int i=0;i<N;i++){
            cuts += (A[i]+mid-1)/mid - 1;
            if(cuts>K){ ok=false; break; }
        }
        if(ok){ ans=mid; hi=mid-1; }
        else lo=mid+1;
    }
    printf("%lld\n",ans);
    return 0;
}
