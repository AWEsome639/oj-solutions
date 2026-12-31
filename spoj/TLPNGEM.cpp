#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    static char buf[10005];
    while(T--){
        scanf("%s",buf);
        int n=(int)strlen(buf);
        vector<int> tel; for(int i=0;i<n;i++) if(buf[i]=='@') tel.push_back(i);
        int lastGem=-1; for(int i=0;i<n;i++) if(buf[i]=='*') lastGem=i;
        vector<int> gemPref(n+1,0);
        for(int i=0;i<n;i++) gemPref[i+1]=gemPref[i]+(buf[i]=='*');
        const int INF=1e9;
        vector<int> dp(n,INF);
        dp[0]=0;
        // index into tel for positions
        vector<int> tid(n,-1);
        for(int k=0;k<(int)tel.size();k++) tid[tel[k]]=k;
        for(int i=0;i<n;i++){
            if(dp[i]>=INF) continue;
            if(i+1<n) dp[i+1]=min(dp[i+1],dp[i]+1);
            if(tid[i]>=0){
                int k=tid[i];
                for(int j=k+1;j<=k+3 && j<(int)tel.size();j++){
                    int to=tel[j];
                    if(gemPref[to]-gemPref[i+1]>0) continue; // would skip a gem
                    dp[to]=min(dp[to],dp[i]+3);
                }
            }
        }
        printf("%d\n", lastGem<0?0:dp[lastGem]);
    }
    return 0;
}
