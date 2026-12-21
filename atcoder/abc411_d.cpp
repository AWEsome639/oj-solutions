#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;scanf("%d %d",&N,&Q);vector<int> cur(N+1,0);int srv=0;
 vector<int> prevNode; vector<string> piece; prevNode.push_back(-1); piece.push_back("");
 int tot=1;
 for(int i=0;i<Q;i++){int t,p;scanf("%d %d",&t,&p);
   if(t==1){ cur[p]=srv; }
   else if(t==3){ srv=cur[p]; }
   else { char buf[1000005]; scanf("%s",buf); prevNode.push_back(cur[p]); piece.push_back(string(buf)); cur[p]=tot++; }
 }
 string ans; int u=srv; vector<int> chain; while(u>0){ chain.push_back(u); u=prevNode[u]; }
 for(int i=(int)chain.size()-1;i>=0;i--) ans+=piece[chain[i]];
 printf("%s\n", ans.c_str()); return 0;}
