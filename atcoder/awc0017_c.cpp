#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,Q; if(scanf("%d %d",&N,&Q)!=2) return 0;
    vector<long long> C(N+1);
    vector<int> P(N+2,0);
    for(int i=1;i<=N;i++) scanf("%lld",&C[i]);
    for(int i=1;i<=N-1;i++) P[i]=P[i-1]+(C[i]==C[i+1]?1:0);
    P[N]=P[N-1];
    while(Q--){
        int l,r; scanf("%d %d",&l,&r);
        if(l>r) swap(l,r);
        int ans = r-1>=l ? P[r-1]-P[l-1] : 0;
        printf("%d\n",ans);
    }
    return 0;
}
