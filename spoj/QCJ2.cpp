#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    const ll MOD=761238923;
    static ll cat[105];
    cat[0]=1;
    for(int n=1;n<=100;n++){
        ll s=0;
        for(int i=0;i<n;i++) s=(s+cat[i]*cat[n-1-i])%MOD;
        cat[n]=s;
    }
    int n;
    while(scanf("%d",&n)==1 && n!=0){
        printf("%lld\n",cat[n]);
    }
    return 0;
}
