#include <cstdio>
#include <vector>
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;
while(T--){int n,k;if(scanf("%d %d",&n,&k)!=2)break;
 if(k<0){printf("0\n");continue;}
 ll ans=0;std::vector<ll> cur(k+1,0),nxt(k+1,0);
 for(int d=1;d<=9&&d<=k;d++)cur[d]=1;
 for(int d=1;d<=k;d++)ans+=cur[d];
 for(int L=2;L<=n;L++){
  std::fill(nxt.begin(),nxt.end(),0);
  for(int s=0;s<=k;s++){if(!cur[s])continue;for(int d=0;d<=9&&s+d<=k;d++)nxt[s+d]+=cur[s];}
  cur.swap(nxt);
  for(int s=0;s<=k;s++)ans+=cur[s];}
 printf("%lld\n",ans);}
return 0;}
