#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<long long> save;
    long long tot=0;
    for(int i=0;i<N;i++){ long long A,B; scanf("%lld %lld",&A,&B); tot+=A; save.push_back(A-B); }
    sort(save.rbegin(),save.rend());
    for(int i=0;i<K&&i<N;i++) tot-=save[i];
    printf("%lld\n",tot);
    return 0;
}
