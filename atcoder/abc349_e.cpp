#include <bits/stdc++.h>
using namespace std;
long long A[9], total9=0, redSum[512];
int lineMask[8];
signed char memo[2][512][512], vis[2][512][512];
bool f(int red,int blue){
    int filled=red|blue;
    int turn=__builtin_popcount(filled)&1; // 0:Takahashi(red)
    if(vis[turn][red][blue]) return memo[turn][red][blue]!=0;
    vis[turn][red][blue]=1;
    bool res=false;
    for(int c=0;c<9;c++){
        int bit=1<<c; if(filled&bit) continue;
        int nred=red, nblue=blue;
        if(turn==0) nred|=bit; else nblue|=bit;
        int own = (turn==0)? nred : nblue;
        bool line=false;
        for(int k=0;k<8;k++) if((own&lineMask[k])==lineMask[k]){ line=true; break; }
        bool win;
        if(line) win=true;
        else if((nred|nblue)==511){
            long long s=2*redSum[nred]-total9; // red - blue
            win = (turn==0)? (s>0) : (s<0);
        } else win = !f(nred,nblue);
        if(win){ res=true; break; }
    }
    memo[turn][red][blue]= res?1:0;
    return res;
}
int main(){
    for(int i=0;i<9;i++) scanf("%lld",&A[i]);
    for(int i=0;i<9;i++) total9+=A[i];
    for(int m=0;m<512;m++){ long long s=0; for(int i=0;i<9;i++) if(m>>i&1) s+=A[i]; redSum[m]=s; }
    int lines[8][3]={{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for(int k=0;k<8;k++) lineMask[k]=(1<<lines[k][0])|(1<<lines[k][1])|(1<<lines[k][2]);
    bool tWins=false;
    for(int c=0;c<9;c++){
        int bit=1<<c;
        bool line=false;
        for(int k=0;k<8;k++) if((bit&lineMask[k])==lineMask[k]) line=true;
        bool win;
        if(line) win=true;
        else if(bit==511) win=true;
        else win=!f(bit,0);
        if(win){ tWins=true; break; }
    }
    printf("%s\n", tWins?"Takahashi":"Aoki");
    return 0;
}
