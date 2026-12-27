#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    static int cnt[2005];
    for(int tc=1;tc<=T;tc++){
        int X,N;
        scanf("%d %d",&X,&N);
        memset(cnt,0,sizeof(cnt));
        long long ans=0;
        for(int i=0;i<N;i++){
            int c; scanf("%d",&c);
            int need=X-c;
            if(need>=0 && need<=2004) ans += cnt[need];
            if(c>=0 && c<=2004) cnt[c]++;
        }
        printf("%d. %lld\n", tc, ans);
    }
    return 0;
}
