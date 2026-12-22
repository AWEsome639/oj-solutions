#include <bits/stdc++.h>
using namespace std;
int bel[300005],nxt[300005];
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;
 for(int i=0;i<Q;i++){int C,P;scanf("%d %d",&C,&P);int B=bel[C];if(B)nxt[B]=0;bel[C]=P;nxt[P]=C;}
 string out;out.reserve((size_t)N*4);
 for(int i=1;i<=N;i++){int cnt=0;if(bel[i]==0){int v=i;while(v){cnt++;v=nxt[v];}}out+=to_string(cnt);out+=(i==N?'\n':' ');}
 fputs(out.c_str(),stdout);return 0;}
