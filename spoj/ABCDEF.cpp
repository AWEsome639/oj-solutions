#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<ll> S(N);
    for(int i=0;i<N;i++) scanf("%lld",&S[i]);
    vector<ll> rhs;
    rhs.reserve((size_t)N*N*N);
    for(int d=0;d<N;d++) if(S[d]!=0){
        for(int e=0;e<N;e++){
            ll es=S[d]*(S[e]+0); // placeholder
            for(int f=0;f<N;f++){
                rhs.push_back(S[d]*(S[e]+S[f]));
            }
        }
    }
    sort(rhs.begin(), rhs.end());
    ll ans=0;
    for(int a=0;a<N;a++){
        for(int b=0;b<N;b++){
            ll ab=S[a]*S[b];
            for(int c=0;c<N;c++){
                ll v=ab+S[c];
                auto range=equal_range(rhs.begin(), rhs.end(), v);
                ans += range.second - range.first;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
