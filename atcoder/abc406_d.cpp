#include <bits/stdc++.h>
using namespace std;
int main(){int H,W,N;scanf("%d %d %d",&H,&W,&N);vector<vector<int>> rowList(H+1),colList(W+1);vector<char> dead(N,0);
 for(int i=0;i<N;i++){int x,y;scanf("%d %d",&x,&y);rowList[x].push_back(i);colList[y].push_back(i);}
 int Q;scanf("%d",&Q);string out;out.reserve(Q*8);
 while(Q--){int t,v;scanf("%d %d",&t,&v);
   if(t==1){long long cnt=0;for(int id:rowList[v])if(!dead[id]){dead[id]=1;cnt++;}rowList[v].clear();out+=to_string(cnt);out+='\n';}
   else{long long cnt=0;for(int id:colList[v])if(!dead[id]){dead[id]=1;cnt++;}colList[v].clear();out+=to_string(cnt);out+='\n';}
 }
 fputs(out.c_str(),stdout);return 0;}
