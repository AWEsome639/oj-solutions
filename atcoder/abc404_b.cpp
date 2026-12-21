#include <bits/stdc++.h>
using namespace std;
int main(){int N;cin>>N;vector<string>S(N),T(N);for(auto&x:S)cin>>x;for(auto&x:T)cin>>x;
 int ans=1e9;vector<string> cur=S;
 for(int r=0;r<4;r++){int diff=0;for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(cur[i][j]!=T[i][j])diff++;ans=min(ans,r+diff);vector<string> nx(N,string(N,' '));for(int i=0;i<N;i++)for(int j=0;j<N;j++)nx[i][j]=cur[N-1-j][i];cur=nx;}
 printf("%d\n",ans);return 0;}
