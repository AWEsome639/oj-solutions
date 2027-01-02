#include <bits/stdc++.h>
using namespace std;
int main(){int N,M; if(scanf("%d %d",&N,&M)!=2)return 0;
 vector<int> cnt(N+1,0); long long ans=0; int mxOther=0;
 for(int i=0;i<M;i++){int p; scanf("%d",&p);
  if(p==2){cnt[2]++; if(mxOther>cnt[2]) ans++;}
  else {cnt[p]++; if(cnt[p]>mxOther) mxOther=cnt[p];}
 }
 printf("%lld\n",ans); return 0;}
