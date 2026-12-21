#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N;static char buf[300000];scanf("%d %s",&N,buf);int M=1<<N;vector<char> reach(M,0);reach[0]=1;
 for(int mask=1;mask<M;mask++){ if(buf[mask-1]=='1') continue; for(int b=0;b<N;b++) if((mask>>b&1)&&reach[mask^(1<<b)]){reach[mask]=1;break;} }
 printf("%s\n", reach[M-1]?"Yes":"No"); }
 return 0;}
