#include <bits/stdc++.h>
using namespace std;
static int dp[1005][1005];
static int gPrev[1005], gCur[1005];
static int mPrev[1005], mCur[1005];
int main(){
    int K;
    char sbuf[1005], tbuf[1005];
    while(scanf("%d",&K)==1 && K){
        scanf("%s", sbuf);
        scanf("%s", tbuf);
        string s(sbuf), t(tbuf);
        int n=(int)s.size(), m=(int)t.size();
        const int NEG=-1000000000;
        for(int j=0;j<=m;j++){
            dp[0][j]=0;
            mPrev[j]=0;
            gPrev[j]=NEG;
        }
        for(int i=1;i<=n;i++){
            dp[i][0]=0;
            mCur[0]=0;
            gCur[0]=NEG;
            for(int j=1;j<=m;j++){
                if(s[i-1]==t[j-1]) mCur[j]=mPrev[j-1]+1;
                else mCur[j]=0;
                int best = max(dp[i-1][j], dp[i][j-1]);
                if(mCur[j]>=K){
                    int g = dp[i-K][j-K] + K;
                    if(gPrev[j-1] > NEG/2) g = max(g, gPrev[j-1]+1);
                    gCur[j]=g;
                    if(g>best) best=g;
                } else {
                    gCur[j]=NEG;
                }
                dp[i][j]=best;
            }
            for(int j=0;j<=m;j++){
                mPrev[j]=mCur[j];
                gPrev[j]=gCur[j];
            }
        }
        printf("%d\n", n==0||m==0?0:dp[n][m]);
    }
    return 0;
}
