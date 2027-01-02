#include <bits/stdc++.h>
using namespace std;
int main(){
    int K; long long M; if(scanf("%d %lld",&K,&M)!=2) return 0;
    long long s=0;
    for(int i=0;i<K;i++){ long long l; scanf("%lld",&l); s+=l; }
    printf("%lld\n",s%M);
    return 0;
}
