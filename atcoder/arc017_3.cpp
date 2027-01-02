#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long X;
    if(scanf("%d %lld",&N,&X)!=2) return 0;
    vector<long long> w(N);
    for(int i=0;i<N;i++) scanf("%lld",&w[i]);
    int h=N/2, m=N-h;
    vector<long long> A, B;
    A.reserve(1<<h); B.reserve(1<<m);
    for(int mask=0; mask<(1<<h); mask++){
        long long s=0;
        for(int i=0;i<h;i++) if(mask>>i&1) s+=w[i];
        if(s<=X) A.push_back(s);
    }
    for(int mask=0; mask<(1<<m); mask++){
        long long s=0;
        for(int i=0;i<m;i++) if(mask>>i&1) s+=w[h+i];
        if(s<=X) B.push_back(s);
    }
    sort(B.begin(), B.end());
    long long ans=0;
    for(long long a:A){
        long long need=X-a;
        ans += upper_bound(B.begin(), B.end(), need) - lower_bound(B.begin(), B.end(), need);
    }
    printf("%lld\n", ans);
    return 0;
}
