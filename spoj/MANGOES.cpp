#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll N; scanf("%lld",&N);
        ll k=(N-1)/2;
        ll s=k*k;
        printf("%lld\n", s%N);
    }
    return 0;
}
