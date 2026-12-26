#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
static void print128(i128 x){
    if(x==0){ putchar('0'); putchar('\n'); return; }
    char s[60]; int n=0;
    while(x>0){ s[n++]='0'+(int)(x%10); x/=10; }
    while(n--) putchar(s[n]);
    putchar('\n');
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long N; scanf("%lld",&N);
        i128 ans=(i128)N*(N+1)*(N+2)/2;
        print128(ans);
    }
    return 0;
}
