#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    long long mx=LLONG_MIN; int cnt=0;
    for(int i=0;i<N;i++){ long long h; scanf("%lld",&h); if(h>mx){ mx=h; cnt++; } }
    printf("%d\n",cnt);
    return 0;
}
