#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    long long prev=-1, tot=0;
    for(int i=0;i<N;i++){ long long d; scanf("%lld",&d); if(i==0) tot+=d; else if(d>prev) tot+=d/2; else tot+=d; prev=d; }
    printf("%lld\n",tot);
    return 0;
}
