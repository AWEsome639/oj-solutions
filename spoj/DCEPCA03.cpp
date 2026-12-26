#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll phi[10005];
int main(){
    for(int i=0;i<=10000;i++) phi[i]=i;
    for(int p=2;p<=10000;p++){
        if(phi[p]==p){
            for(int k=p;k<=10000;k+=p) phi[k]=phi[k]/p*(p-1);
        }
    }
    phi[1]=1;
    static ll pref[10005];
    for(int i=1;i<=10000;i++) pref[i]=pref[i-1]+phi[i];
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        ll s=pref[n];
        printf("%lld\n",s*s);
    }
    return 0;
}
