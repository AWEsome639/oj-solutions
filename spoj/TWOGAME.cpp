#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static ull gcd_u(ull a, ull b){ while(b){ ull t=a%b; a=b; b=t; } return a; }
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ull A,B; scanf("%llu %llu",&A,&B);
        ull g=gcd_u(A,B);
        /* pair reachable from (1,1) iff gcd is a power of two */
        puts((g & (g-1))==0 ? "Y" : "N");
    }
    return 0;
}
