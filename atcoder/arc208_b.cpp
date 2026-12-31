#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; long long K; scanf("%d %lld",&N,&K);
        long long denom;
        if(N-1>=31) denom=(long long)1e18;
        else denom=(1LL<<(N-1))-1;
        long long s=1+(K+denom-1)/denom;
        if(s<2) s=2;
        vector<long long> a; a.push_back(s);
        long long rem=K;
        for(int i=1;i<=N-1;i++){
            long long cap=a[i-1]-1;
            long long take=min(rem,cap);
            a.push_back(a[i-1]+take);
            rem-=take;
        }
        for(int i=0;i<N;i++) printf("%lld%c",a[i],(i+1==N)?'\n':' ');
    }
    return 0;
}
