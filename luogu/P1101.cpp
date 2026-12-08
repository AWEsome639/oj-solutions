#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<vector<char>> g(n, vector<char>(n,0));
    char buf[128];
    for(int i=0;i<n;i++){
        if(scanf("%s",buf)!=1) return 0;
        for(int j=0;j<n;j++) g[i][j]=buf[j];
    }
    const char* W="yizhong";
    int L=7;
    vector<vector<char>> keep(n, vector<char>(n,0));
    const int dx[8]={-1,-1,-1,0,0,1,1,1};
    const int dy[8]={-1,0,1,-1,1,-1,0,1};
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){
        if(g[i][j]!='y') continue;
        for(int k=0;k<8;k++){
            bool ok=true;
            int rr[7],cc[7];
            for(int t=0;t<L;t++){
                int r=i+dx[k]*t, c=j+dy[k]*t;
                if(r<0||r>=n||c<0||c>=n||g[r][c]!=W[t]){ ok=false; break; }
                rr[t]=r; cc[t]=c;
            }
            if(ok) for(int t=0;t<L;t++) keep[rr[t]][cc[t]]=1;
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++) putchar(keep[i][j]? g[i][j] : '*');
        putchar('\n');
    }
    return 0;
}
