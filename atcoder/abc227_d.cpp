#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<ll> A(N); ll tot=0;
    for(int i=0;i<N;i++){ scanf("%lld",&A[i]); tot+=A[i]; }
    ll lo=0, hi=tot/K;
    while(lo<hi){
        ll mid=(lo+hi+1)/2;
        __int128 s=0;
        for(int i=0;i<N;i++) s+= min(A[i],mid);
        if(s>=(__int128)mid*K) lo=mid; else hi=mid-1;
    }
    printf("%lld\n",lo);
    return 0;
}
