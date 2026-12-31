#include <bits/stdc++.h>
using namespace std;
int p[100005];
int find(int x){while(p[x]!=x){p[x]=p[p[x]];x=p[x];}return x;}
int main(){int n,m;scanf("%d %d",&n,&m);vector<int> a(n+1);for(int i=1;i<=n;i++){scanf("%d",&a[i]);p[i]=i;}for(int i=0;i<m;i++){int x,y;scanf("%d %d",&x,&y);int rx=find(x),ry=find(y);if(rx!=ry)p[rx]=ry;}int ans=0;for(int i=1;i<=n;i++)if(find(i)==find(a[i]))ans++;printf("%d\n",ans);}
