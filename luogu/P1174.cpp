#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n,m,k; if(scanf("%d%d%d",&n,&m,&k)!=3) return 0;
    vector<vector<int>> f(n, vector<int>(m));
    vector<vector<char>> y(n, vector<char>(m));
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){char c;scanf("%d %c",&f[i][j],&c);y[i][j]=(c=='Y');}
    const int NEG=-1e9;
    vector<int> dp(k+1,NEG); dp[k]=0;
    for(int j=0;j<m;j++){
        vector<int> ndp=dp;
        int score=0, reward=0;
        vector<int> need(n+1,0);
        for(int t=1;t<=n;t++){
            int i=n-t; // bottom current
            score+=f[i][j]; reward+=y[i][j];
            int net=t-reward;
            need[t]=max(need[t-1], net);
            for(int b=0;b<=k;b++){
                if(dp[b]<=NEG/2) continue;
                if(b<need[t]) continue;
                int nb=b-net; if(nb<0) continue; if(nb>k) nb=k;
                ndp[nb]=max(ndp[nb], dp[b]+score);
            }
        }
        dp.swap(ndp);
    }
    printf("%d\n",*max_element(dp.begin(),dp.end()));
    return 0;
}
