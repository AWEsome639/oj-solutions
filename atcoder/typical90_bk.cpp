#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;scanf("%d %d",&H,&W);
 vector<vector<int>> P(H,vector<int>(W));
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)scanf("%d",&P[i][j]);
 int best=0;
 for(int mask=1;mask<(1<<H);mask++){
   int cnt=__builtin_popcount(mask);
   unordered_map<int,int> mp;mp.reserve(W*2);
   for(int j=0;j<W;j++){
     int v=-1;bool ok=true;
     for(int i=0;i<H;i++){if(!(mask>>i&1))continue;if(v==-1)v=P[i][j];else if(P[i][j]!=v){ok=false;break;}}
     if(ok&&v!=-1)mp[v]++;
   }
   for(auto&kv:mp)best=max(best,cnt*kv.second);
 }
 printf("%d\n",best);return 0;}
