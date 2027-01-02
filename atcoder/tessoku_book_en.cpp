#include <bits/stdc++.h>
using namespace std;
int f[100005];
int find(int x){while(f[x]!=x){f[x]=f[f[x]];x=f[x];}return x;}
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
vector<tuple<int,int,int>>e(M);
for(int i=0;i<M;i++){int a,b,c;scanf("%d %d %d",&a,&b,&c);e[i]={c,a,b};}
sort(e.begin(),e.end(),greater<tuple<int,int,int>>());
for(int i=1;i<=N;i++)f[i]=i;
long long ans=0;int used=0;
for(auto [c,a,b]:e){int x=find(a),y=find(b);if(x!=y){f[x]=y;ans+=c;used++;if(used==N-1)break;}}
printf("%lld\n",ans);return 0;}
