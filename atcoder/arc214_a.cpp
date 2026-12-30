#include <cstdio>
int main(){
    int n; static char g[105][105];
    if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++) if(scanf("%s",g[i])!=1) return 0;
    int val[205];
    for(int i=0;i<2*n;i++) val[i]=-1;
    for(int i=0;i<n;i++) for(int j=0;j<n;j++){
        if(g[i][j]=='?') continue;
        int v=g[i][j]-'0';
        if(val[i+j]<0) val[i+j]=v;
        else if(val[i+j]!=v){ printf("-1\n"); return 0; }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++) putchar(val[i+j]<0?'0':(char)('0'+val[i+j]));
        putchar('\n');
    }
    return 0;
}
