#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;char buf[40];for(int z=1;z<=T;z++){int N,L;scanf("%d %d",&N,&L);vector<int> lad(N+1,-1);for(int i=0;i<L;i++){int x,y;scanf("%d %d",&x,&y);if(x>=1&&x<N)lad[x]=y;}vector<long long> ways(N+2,0);ways[N]=1;for(int i=N-1;i>=1;i--){long long w=ways[i+1];if(lad[i]!=-1)w+=ways[lad[i]];ways[i]=w%1000000007LL;}int l=sprintf(buf,"Case #%d: %lld\n",z,ways[1]);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
