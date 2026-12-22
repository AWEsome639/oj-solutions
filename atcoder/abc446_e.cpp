#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int M,A,B;if(scanf("%d %d %d",&M,&A,&B)!=3)return 0;
 int S=M*M;
 vector<int> head(S,-1),nxt(S,-1);
 vector<unsigned char> bad(S,0);
 for(int u=0;u<M;u++)for(int v=0;v<M;v++){
   int w=(int)(((ll)A*v+(ll)B*u)%M);
   int to=v*M+w; int idx=u*M+v;
   nxt[idx]=head[to]; head[to]=idx;
   if(u==0||v==0) bad[idx]=1;
 }
 vector<int> q; q.reserve(S);
 for(int i=0;i<S;i++) if(bad[i]) q.push_back(i);
 for(size_t qi=0; qi<q.size(); ++qi){int x=q[qi]; for(int e=head[x]; e!=-1; e=nxt[e]){ if(!bad[e]){bad[e]=1; q.push_back(e);} } }
 ll good=0; for(int i=0;i<S;i++) if(!bad[i]) good++;
 printf("%lld\n",good);return 0;}
