#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W;
    if(scanf("%d %d",&H,&W)!=2) return 0;
    const int INF=1e9;
    vector<vector<int>> d(H, vector<int>(W, INF));
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) scanf("%d",&d[i][j]);
    // forward pass: neighbors (-1,-1),(-1,0),(-1,+1),(0,-1)
    for(int i=0;i<H;i++){
        for(int j=0;j<W;j++){
            int best=d[i][j];
            if(i>0){
                best=min(best, d[i-1][j]+1);
                if(j>0) best=min(best, d[i-1][j-1]+1);
                if(j+1<W) best=min(best, d[i-1][j+1]+1);
            }
            if(j>0) best=min(best, d[i][j-1]+1);
            d[i][j]=best;
        }
    }
    // backward pass: neighbors (+1,+1),(+1,0),(+1,-1),(0,+1)
    for(int i=H-1;i>=0;i--){
        for(int j=W-1;j>=0;j--){
            int best=d[i][j];
            if(i+1<H){
                best=min(best, d[i+1][j]+1);
                if(j>0) best=min(best, d[i+1][j-1]+1);
                if(j+1<W) best=min(best, d[i+1][j+1]+1);
            }
            if(j+1<W) best=min(best, d[i][j+1]+1);
            d[i][j]=best;
        }
    }
    int ans=0;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        int border=min(min(i+1,H-i), min(j+1,W-j));
        int n=min(d[i][j], border);
        if(n>ans) ans=n;
    }
    printf("%d\n", ans);
    return 0;
}
