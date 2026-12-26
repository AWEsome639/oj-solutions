#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int c;
    if(scanf("%d",&c)!=1) return 0;
    while(c--){
        ll n; scanf("%lld",&n);
        if(n==0){ printf("Yes\n"); continue; }
        ll x=n; bool ok=true;
        for(ll p=2; p*p<=x; p+=(p==2?1:2)){
            if(x%p==0){
                int e=0;
                while(x%p==0){ x/=p; e++; }
                if(p%4==3 && (e&1)){ ok=false; break; }
            }
        }
        if(ok && x>1 && x%4==3) ok=false;
        printf("%s\n", ok?"Yes":"No");
    }
    return 0;
}
