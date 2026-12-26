#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        long long E,N;
        scanf("%lld %lld",&E,&N);
        long long ans=min(min(E,N),(E+N)/3);
        printf("%lld\n",ans);
    }
    return 0;
}
