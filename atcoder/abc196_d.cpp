#include <bits/stdc++.h>
using namespace std;
int H,W,A;long long ans=0;
void dfs(int mask,int rem){int tot=H*W;int cells=tot-__builtin_popcount((unsigned)mask);if(2*rem>cells)return;int idx=0;while(idx<tot&&((mask>>idx)&1))idx++;if(idx==tot){if(rem==0)ans++;return;}dfs(mask|(1<<idx),rem);if(rem>0){int r=idx/W,c=idx%W;if(c+1<W&&!((mask>>(idx+1))&1))dfs(mask|(1<<idx)|(1<<(idx+1)),rem-1);if(r+1<H&&!((mask>>(idx+W))&1))dfs(mask|(1<<idx)|(1<<(idx+W)),rem-1);}}
int main(){int b;scanf("%d %d %d %d",&H,&W,&A,&b);dfs(0,A);printf("%lld\n",ans);}
