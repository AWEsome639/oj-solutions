#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> V(N);
    for(int i=0;i<N;i++) scanf("%lld",&V[i]);
    sort(V.begin(),V.end());
    printf("%lld\n", V[N-1]-V[0]);
    return 0;
}
