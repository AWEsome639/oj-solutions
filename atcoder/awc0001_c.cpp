#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<long long> d(N);
    long long tot=0;
    for(int i=0;i<N;i++){ scanf("%lld",&d[i]); tot+=d[i]; }
    sort(d.rbegin(),d.rend());
    long long save=0; for(int i=0;i<K&&i<N;i++) save+=d[i];
    printf("%lld\n",tot-save);
    return 0;
}
