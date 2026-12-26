#include <bits/stdc++.h>
using namespace std;
static char g[105][105], ng[105][105];
static char pred(char c){
    if(c=='W') return 'G';
    if(c=='A') return 'W';
    return 'A';
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int r,c,n; scanf("%d %d %d",&r,&c,&n);
        for(int i=0;i<r;i++) scanf("%s",g[i]);
        for(int day=0;day<n;day++){
            for(int i=0;i<r;i++) for(int j=0;j<c;j++){
                char p=pred(g[i][j]);
                ng[i][j]=g[i][j];
                if(i>0&&g[i-1][j]==p) ng[i][j]=p;
                if(i+1<r&&g[i+1][j]==p) ng[i][j]=p;
                if(j>0&&g[i][j-1]==p) ng[i][j]=p;
                if(j+1<c&&g[i][j+1]==p) ng[i][j]=p;
            }
            for(int i=0;i<r;i++) for(int j=0;j<c;j++) g[i][j]=ng[i][j];
        }
        for(int i=0;i<r;i++){ g[i][c]=0; printf("%s\n",g[i]); }
    }
    return 0;
}
