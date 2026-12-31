#include <bits/stdc++.h>
using namespace std;
int p[200005];
int f(int x){while(p[x]!=x)x=p[x]=p[p[x]];return x;}
int main(){int N,M;scanf("%d %d",&N,&M);
vector<tuple<long long,int,int>> e(M);long long tot=0;
for(int i=0;i<M;i++){int a,b;long long c;scanf("%d %d %lld",&a,&b,&c);e[i]={c,a,b};tot+=c;}
sort(e.begin(),e.end());
for(int i=1;i<=N;i++)p[i]=i;
long long mst=0,extra=0;
vector<char> used(M,0);
for(int i=0;i<M;i++){long long c;int a,b;tie(c,a,b)=e[i];int ra=f(a),rb=f(b);if(ra!=rb){p[ra]=rb;mst+=c;used[i]=1;}}
for(int i=0;i<M;i++){long long c;int a,b;tie(c,a,b)=e[i];if(!used[i]&&c<0)extra+=c;}
printf("%lld\n",tot-mst-extra);return 0;}
