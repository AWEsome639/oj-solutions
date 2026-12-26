#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static ull gcd3(ull a, ull b){
    while(b){ ull t=a%b; a=b; b=t; }
    return a;
}
int main(){
    ull a,b,c;
    while(scanf("%llu %llu %llu",&a,&b,&c)==3){
        ull g=gcd3(a,b);
        g=gcd3(g,c);
        printf("%llu\n",g);
    }
    return 0;
}
