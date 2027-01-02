#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ll L, W;
    if(scanf("%lld %lld",&L,&W)!=2) return 0;
    int c = 0;
    while(L > W){ L = (L+1)/2; c++; }
    printf("%d\n", c);
    return 0;
}
