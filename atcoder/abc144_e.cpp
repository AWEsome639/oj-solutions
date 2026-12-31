#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N; ll K;
ll A[200005], F[200005];
bool ok(ll X){
    __int128 need=0;
    for(int i=0;i<N;i++){
        ll lim = X/F[i];
        if(A[i]>lim) need += (A[i]-lim);
        if(need>K) return false;
    }
    return need<=K;
}
int main(){
    scanf("%d %lld",&N,&K);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    for(int i=0;i<N;i++) scanf("%lld",&F[i]);
    sort(A,A+N); sort(F,F+N,greater<ll>());
    ll lo=0, hi=1000000000000000000LL;
    while(lo<hi){ ll mid=lo+(hi-lo)/2; if(ok(mid)) hi=mid; else lo=mid+1; }
    printf("%lld\n",lo);
    return 0;
}
