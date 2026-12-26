#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int W,H; cin>>W>>H;
        vector<string> g(H);
        for(int i=0;i<H;i++) cin>>g[i];
        const int NEG=-1000000000;
        vector<vector<int>> dp(H, vector<int>(H, NEG)), ndp(H, vector<int>(H, NEG));
        auto star=[&](int r,int c)->int{ return g[r][c]=='*'?1:0; };
        dp[0][0]=star(0,0);
        int last=H+W-2;
        for(int k=1;k<=last;k++){
            for(int i=0;i<H;i++) fill(ndp[i].begin(), ndp[i].end(), NEG);
            int rlo=max(0,k-(W-1)), rhi=min(H-1,k);
            int plo=max(0,k-1-(W-1)), phi=min(H-1,k-1);
            for(int r1=rlo;r1<=rhi;r1++){
                int c1=k-r1;
                if(g[r1][c1]=='#') continue;
                for(int r2=rlo;r2<=rhi;r2++){
                    int c2=k-r2;
                    if(g[r2][c2]=='#') continue;
                    int best=NEG;
                    for(int dr1=0;dr1<=1;dr1++){
                        int p1=r1-dr1;
                        if(p1<plo||p1>phi) continue;
                        for(int dr2=0;dr2<=1;dr2++){
                            int p2=r2-dr2;
                            if(p2<plo||p2>phi) continue;
                            if(dp[p1][p2]>best) best=dp[p1][p2];
                        }
                    }
                    if(best<=NEG/2) continue;
                    int gain=star(r1,c1);
                    if(r1!=r2) gain+=star(r2,c2);
                    ndp[r1][r2]=max(ndp[r1][r2], best+gain);
                }
            }
            dp.swap(ndp);
        }
        cout << dp[H-1][H-1] << '\n';
    }
    return 0;
}
