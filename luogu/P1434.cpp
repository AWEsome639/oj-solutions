#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2)return 0;
    int N=n*m;
    vector<int> h(N);
    for(int i=0;i<N;i++){ if(scanf("%d",&h[i])!=1) return 0; }
    vector<int> idx(N);
    for(int i=0;i<N;i++) idx[i]=i;
    sort(idx.begin(), idx.end(), [&](int a,int b){ return h[a]<h[b]; });
    vector<int> dp(N,1);
    int ans=1;
    const int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    for(int t=0;t<N;t++){
        int c=idx[t], r=c/m, cc=c%m;
        int best=0;
        for(int k=0;k<4;k++){
            int nr=r+dx[k], nc=cc+dy[k];
            if(nr<0||nr>=n||nc<0||nc>=m) continue;
            int nb=nr*m+nc;
            if(h[nb]<h[c] && dp[nb]>best) best=dp[nb];
        }
        dp[c]=best+1;
        if(dp[c]>ans) ans=dp[c];
    }
    printf("%d\n", ans);
    return 0;
}
