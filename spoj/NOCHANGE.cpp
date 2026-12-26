#include <bits/stdc++.h>
using namespace std;
int main(){
    int x,k;
    while(scanf("%d",&x)==1 && scanf("%d",&k)==1){
        vector<int> v(k);
        for(int i=0;i<k;i++) scanf("%d",&v[i]);
        vector<int> S(k);
        int s=0;
        for(int i=0;i<k;i++){ s+=v[i]; S[i]=s; }
        vector<char> dp(x+1,0);
        dp[0]=1;
        for(int c: S){
            for(int t=c;t<=x;t++) if(dp[t-c]) dp[t]=1;
        }
        printf("%s\n", dp[x]?"YES":"NO");
    }
    return 0;
}
