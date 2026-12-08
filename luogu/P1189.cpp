#include <cstdio>
#include <vector>
#include <string>
using namespace std;
int main(){
    int R,C; if(scanf("%d%d",&R,&C)!=2) return 0;
    vector<string> g(R);
    for(int i=0;i<R;i++){char buf[105];scanf("%s",buf);g[i]=buf;}
    int N;scanf("%d",&N);
    vector<vector<char>> cur(R, vector<char>(C,0));
    for(int i=0;i<R;i++)for(int j=0;j<C;j++)if(g[i][j]=='*')cur[i][j]=1;
    int dx[4]={-1,1,0,0},dy[4]={0,0,-1,1};
    while(N--){
        char dir[10];scanf("%s",dir);
        int k=0;
        if(dir[0]=='N')k=0; else if(dir[0]=='S')k=1; else if(dir[0]=='W')k=2; else k=3;
        vector<vector<char>> nxt(R, vector<char>(C,0));
        for(int i=0;i<R;i++)for(int j=0;j<C;j++)if(cur[i][j]){
            int x=i+dx[k],y=j+dy[k];
            while(x>=0&&x<R&&y>=0&&y<C&&g[x][y]!='X'){
                nxt[x][y]=1; x+=dx[k]; y+=dy[k];
            }
        }
        cur.swap(nxt);
    }
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++){
            if(cur[i][j]) putchar('*');
            else if(g[i][j]=='X') putchar('X');
            else putchar('.');
        }
        putchar('\n');
    }
    return 0;
}
