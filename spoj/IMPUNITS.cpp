#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N;
    while(scanf("%d",&N)==1 && N!=-1){
        ll C=1,D=1;
        for(int i=0;i<N-1;i++){
            ll A,B; scanf("%lld %lld",&A,&B);
            C*=A; D*=B;
            ll g=__gcd(C,D);
            C/=g; D/=g;
        }
        printf("%lld %lld\n",C,D);
    }
    return 0;
}
