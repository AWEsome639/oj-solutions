#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;
 while(T--){int N,W;scanf("%d %d",&N,&W);vector<ll>C(N+1);for(int i=1;i<=N;i++)scanf("%lld",&C[i]);
   int M=2*W;vector<ll>s(M,0);for(int i=1;i<=N;i++)s[i%M]+=C[i];
   ll cur=0;for(int k=0;k<W;k++)cur+=s[k];ll best=cur;
   for(int st=1;st<M;st++){cur-=s[st-1];cur+=s[(st+W-1)%M];if(cur<best)best=cur;}
   out+=to_string(best);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
