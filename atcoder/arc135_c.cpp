#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> A(N);
    for(auto &x:A) scanf("%lld",&x);
    int cnt[31]={0};
    for(int i=0;i<N;i++) for(int b=0;b<31;b++) if(A[i]>>b&1) cnt[b]++;
    long long best=0;
    for(int i=0;i<N;i++) best+=A[i];
    for(int i=0;i<N;i++){
        long long x=A[i], s=0;
        for(int b=0;b<31;b++){
            long long one = (x>>b&1) ? (long long)(N-cnt[b]) : (long long)cnt[b];
            s += one*(1LL<<b);
        }
        if(s>best) best=s;
    }
    printf("%lld\n",best);
    return 0;
}
