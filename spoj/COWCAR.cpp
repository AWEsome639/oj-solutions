#include <bits/stdc++.h>
using namespace std;
int main(){
    int N, M, D, L;
    if(scanf("%d %d %d %d",&N,&M,&D,&L)!=4) return 0;
    vector<long long> S(N);
    for(int i=0;i<N;i++) scanf("%lld",&S[i]);
    sort(S.begin(), S.end());
    int placed=0;
    for(int i=0;i<N;i++){
        long long ahead = placed / M;
        long long speed = S[i] - (long long)D * ahead;
        if(speed >= L) placed++;
    }
    printf("%d\n", placed);
    return 0;
}
