#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W; if(scanf("%d %d",&H,&W)!=2) return 0;
    vector<string> S(H);
    for(int i=0;i<H;i++){ char buf[200]; scanf("%s",buf); S[i]=buf; }
    vector<vector<char>> win(H, vector<char>(W,0));
    for(int i=H-1;i>=0;i--) for(int j=W-1;j>=0;j--){
        if(S[i][j]=='#'){ win[i][j]=0; continue; }
        int dr[3]={1,1,0}, dc[3]={0,1,1};
        bool canMove=false, w=false;
        for(int d=0;d<3;d++){
            int ni=i+dr[d], nj=j+dc[d];
            if(ni>=H||nj>=W) continue;
            if(S[ni][nj]=='#') continue;
            canMove=true;
            if(!win[ni][nj]) w=true;
        }
        win[i][j] = (canMove && w) ? 1 : 0;
    }
    printf("%s\n", win[0][0] ? "First" : "Second");
    return 0;
}
