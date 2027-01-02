#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> h(N);
    for(int i=0;i<N;i++) scanf("%lld",&h[i]);
    sort(h.begin(),h.end());
    long long lo=h.front(), hi=h.back();
    long long ans=(hi-lo)+(llabs(lo)+llabs(hi));
    printf("%lld\n",ans);
    return 0;
}
