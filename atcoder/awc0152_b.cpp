#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q,M; if(scanf("%d %d %d",&N,&Q,&M)!=3)return 0;
 vector<long long> A(N+1); for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
 static char buf[200005]; scanf("%s",buf+1);
 vector<int> st(N+1,0); int stamp=0;
 for(int q=0;q<M;q++){int t; scanf("%d",&t);
  if(t==1){int p; char c[4]; scanf("%d %s",&p,c); buf[p]=c[0];}
  else{stamp++; int pos=1; long long sc=0;
   for(int i=1;i<=Q;i++){char c=buf[i];
    if(c=='L'){ if(pos>1) pos--; }
    else if(c=='R'){ if(pos<N) pos++; }
    else if(c=='P'){ if(st[pos]!=stamp){ st[pos]=stamp; sc+=A[pos]; } }
    else { pos=1; }
   }
   printf("%lld\n",sc);
  }
 }
 return 0;}
