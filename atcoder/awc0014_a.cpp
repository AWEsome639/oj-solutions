#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long R,T; if(scanf("%d %lld %lld",&N,&R,&T)!=3) return 0;
    for(int i=0;i<N;i++){ long long p; scanf("%lld",&p); long long byW=T/p; long long r=byW<R?byW:R; printf("%lld", r); putchar(i+1<N?' ':'\n'); }
    return 0;
}
