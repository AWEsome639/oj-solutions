#include <bits/stdc++.h>
using namespace std;
long long gcdll(long long a,long long b){ while(b){ long long t=a%b; a=b; b=t;} return a; }
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long A,B,C,D; scanf("%lld %lld %lld %lld",&A,&B,&C,&D);
        bool ok;
        if(A<B) ok=false;
        else if(D<B) ok=false;
        else if(C>=B-1) ok=true;
        else {
            long long g=gcdll(B,D);
            long long r=A%g;
            long long smax=r + g*((B-1-r)/g);
            ok = (smax<=C);
        }
        puts(ok?"Yes":"No");
    }
    return 0;
}
