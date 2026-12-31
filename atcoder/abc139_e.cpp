#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<vector<int>>a(n,vector<int>(n-1));
 for(int i=0;i<n;i++)for(int j=0;j<n-1;j++){scanf("%d",&a[i][j]);a[i][j]--;}
 vector<int>ptr(n,0),day(n,0);
 queue<int>q;for(int i=0;i<n;i++)q.push(i);
 long long done=0;int ans=0;
 while(!q.empty()){int u=q.front();q.pop();
  if(ptr[u]>=n-1)continue;int v=a[u][ptr[u]];
  if(ptr[v]>=n-1)continue;
  if(a[v][ptr[v]]!=u)continue;
  int md=max(day[u],day[v])+1;day[u]=day[v]=md;if(md>ans)ans=md;
  ptr[u]++;ptr[v]++;done++;
  q.push(u);q.push(v);}
 if(done==(long long)n*(n-1)/2)printf("%d\n",ans);else printf("-1\n");return 0;}
