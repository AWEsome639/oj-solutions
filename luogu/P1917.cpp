#include <cstdio>
#include <string>
using namespace std;
char b[9];
int lines[8][3]={{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
int winner(){
    for(int k=0;k<8;k++){
        char c=b[lines[k][0]];
        if(c=='-') continue;
        if(c==b[lines[k][1]] && c==b[lines[k][2]]) return c=='O'? 1 : -1;
    }
    return 0;
}
int dfs(int turn){   // turn: 1=O 下, -1=X 下；返回 1=O胜, -1=X胜, 0=平
    int w=winner();
    if(w) return w;
    bool full=true;
    for(int i=0;i<9;i++) if(b[i]=='-'){ full=false; break; }
    if(full) return 0;
    if(turn==1){
        int best=-2;
        for(int i=0;i<9;i++) if(b[i]=='-'){
            b[i]='O';
            int v=dfs(-1);
            b[i]='-';
            if(v>best) best=v;
            if(best==1) break;
        }
        return best;
    } else {
        int best=2;
        for(int i=0;i<9;i++) if(b[i]=='-'){
            b[i]='X';
            int v=dfs(1);
            b[i]='-';
            if(v<best) best=v;
            if(best==-1) break;
        }
        return best;
    }
}
int main(){
    char buf[16];
    int cnt=0, co=0, cx=0;
    for(int i=0;i<3;i++){
        if(scanf("%s",buf)!=1) return 0;
        for(int j=0;j<3;j++){
            b[i*3+j]=buf[j];
            if(buf[j]!='-'){ cnt++; if(buf[j]=='O') co++; else cx++; }
        }
    }
    int w=winner();
    if(w==1) printf("xiaoa will win.\n");
    else if(w==-1) printf("uim will win.\n");
    else{
        int turn = (co==cx)? 1 : -1;
        int r=dfs(turn);
        if(r==1) printf("xiaoa will win.\n");
        else if(r==-1) printf("uim will win.\n");
        else printf("Dont know.\n");
    }
    printf("%d\n", cnt);
    return 0;
}
