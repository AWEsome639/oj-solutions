#include <cstdio>
#include <algorithm>
using namespace std;
int W[55],V[55],X[55];bool used[55];
int main(){int n,m,q;scanf("%d %d %d",&n,&m,&q);
 for(int i=0;i<n;i++)scanf("%d %d",&W[i],&V[i]);
 for(int i=0;i<m;i++)scanf("%d",&X[i]);
 while(q--){int L,R;scanf("%d %d",&L,&R);L--;R--;
  int bx[55],bn=0;for(int i=0;i<m;i++)if(i<L||i>R)bx[bn++]=X[i];
  sort(bx,bx+bn);for(int i=0;i<n;i++)used[i]=false;
  long long tot=0;
  for(int b=0;b<bn;b++){int best=-1,bv=-1;
   for(int i=0;i<n;i++)if(!used[i]&&W[i]<=bx[b]&&V[i]>bv){bv=V[i];best=i;}
   if(best>=0){used[best]=true;tot+=bv;}}
  printf("%lld\n",tot);
 }
 return 0;}
