#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        long long ans=0; int seenZero=0;
        for(int i=0;i<n;i++){
            long long x; scanf("%lld",&x);
            if(x==0) seenZero=1;
            else if(seenZero) ans++;
        }
        printf("%lld\n",ans);
    }
    return 0;
}
