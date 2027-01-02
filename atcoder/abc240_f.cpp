#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
int main(){int T;scanf("%d",&T);
 while(T--){int N;ll M;scanf("%d %lld",&N,&M);
  lll A0=0,B0=0;lll best=-((lll)1<<120);
  for(int i=0;i<N;i++){ll x,y;scanf("%lld %lld",&x,&y);
   // max over k in [0,y] of A0 + k*B0 + x*k(k+1)/2
   {
     vector<ll> ks; ks.push_back(1); if(y>1) ks.push_back(y);
     if(x<0){ lll num=-(2*B0+x), den=2*x; lll v=num/den;
       for(lll t=v-2;t<=v+2;t++){ if(t<1||t>y)continue; ks.push_back((ll)t); } }
     for(size_t z=0;z<ks.size();z++){ lll k=ks[z]; lll val=A0+k*B0+x*k*(k+1)/2; if(val>best)best=val; }
   }
   A0=A0+y*B0+x*y*(y+1)/2;
   B0=B0+y*x;
  }

  // print __int128
  if(best==0){printf("0\n");continue;}
  bool neg=best<0; if(neg)best=-best;
  char buf[50];int p=0;while(best>0){buf[p++]='0'+(int)(best%10);best/=10;}
  if(neg)putchar('-');for(int i=p-1;i>=0;i--)putchar(buf[i]);putchar('\n');
 }
 return 0;}
