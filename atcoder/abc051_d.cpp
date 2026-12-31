#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;scanf("%d %d",&n,&m);
 vector<int>a(m),b(m),c(m);
 long long d[105][105];
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=(i==j?0:(long long)1e15);
 for(int i=0;i<m;i++){scanf("%d %d %d",&a[i],&b[i],&c[i]);a[i]--;b[i]--;
  d[a[i]][b[i]]=min(d[a[i]][b[i]],(long long)c[i]);d[b[i]][a[i]]=d[a[i]][b[i]];}
 for(int k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];
 int ans=0;for(int i=0;i<m;i++)if(d[a[i]][b[i]]<c[i])ans++;
 printf("%d\n",ans);return 0;}
