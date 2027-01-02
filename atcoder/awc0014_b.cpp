#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long V; if(scanf("%d %lld",&N,&V)!=2) return 0;
    vector<long long> D(N+1);
    for(int i=1;i<=N-1;i++) scanf("%lld",&D[i]);
    vector<long long> T(N+1);
    for(int i=2;i<=N;i++) scanf("%lld",&T[i]);
    __int128 pref=0; vector<int> res;
    for(int i=2;i<=N;i++){
        pref += (__int128)D[i-1];
        __int128 rhs = (__int128)T[i]*(__int128)V;
        if(pref < rhs) res.push_back(i);
    }
    if(res.empty()) printf("-1\n");
    else { for(size_t k=0;k<res.size();k++){ printf("%d",res[k]); putchar(k+1<res.size()?' ':'\n'); } }
    return 0;
}
