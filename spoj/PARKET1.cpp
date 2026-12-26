#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ll R,B;
    if(scanf("%lld %lld",&R,&B)!=2) return 0;
    ll S=R/2+2;
    ll P=B+2*S-4;
    ll D=S*S-4*P;
    ll d=(ll)sqrt((long double)D);
    while((d+1)*(d+1)<=D) d++;
    while(d*d>D) d--;
    ll L=(S+d)/2, W=(S-d)/2;
    if(L<W) swap(L,W);
    printf("%lld %lld\n",L,W);
    return 0;
}
