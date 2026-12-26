#include <bits/stdc++.h>
using namespace std;
int main(){
    long long A,B,C,D,E,w;
    if(scanf("%lld %lld %lld %lld %lld %lld",&A,&B,&C,&D,&E,&w)!=6) return 0;
    long long total=2*A+4*B+8*C+16*D+32*E;
    if(w>=0 && w%2==0 && w<=total) printf("YES\n");
    else printf("NO\n");
    return 0;
}
