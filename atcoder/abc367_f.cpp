#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int N;ull *pa,*pb;ull h[200005];
ull splitmix(ull x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
int main(){int Q;scanf("%d %d",&N,&Q);
 for(int i=1;i<=N;i++)h[i]=splitmix((ull)i*1000003ULL);
 pa=new ull[N+1];pb=new ull[N+1];pa[0]=pb[0]=0;
 for(int i=1;i<=N;i++){int v;scanf("%d",&v);pa[i]=pa[i-1]+h[v];}
 for(int i=1;i<=N;i++){int v;scanf("%d",&v);pb[i]=pb[i-1]+h[v];}
 while(Q--){int l,r,L,R;scanf("%d %d %d %d",&l,&r,&L,&R);
  ull x=pa[r]-pa[l-1],y=pb[R]-pb[L-1];
  printf("%s\n",x==y?"Yes":"No");}
 return 0;}
