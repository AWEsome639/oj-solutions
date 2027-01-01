#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll lim;
static string X; static int L;
static bool ok(ll base){ // value of X in base `base` <= lim ?
  __int128 v=0;
  for(int i=0;i<L;i++){ v = v*(__int128)base + (X[i]-'0'); if(v> (__int128)lim) return false; }
  return v<=(__int128)lim; }
int main(){ char buf[128]; ll M;
  if(scanf("%s",buf)!=1) return 0; X=buf; if(scanf("%lld",&M)!=1) return 0; lim=M; L=(int)X.size();
  int d=0; for(char c:X) d=max(d,c-'0');
  if(L==1){ printf("%d\n", (ll)d<=M?1:0); return 0; }
  ll lo=d+1, hi=M+1; // invariant: ok(lo) unknown, ok(hi) false
  if(!ok(lo)){ printf("0\n"); return 0; }
  while(hi-lo>1){ ll mid=lo+(hi-lo)/2; if(ok(mid)) lo=mid; else hi=mid; }
  printf("%lld\n", lo-(ll)(d+1)+1);
  return 0; }
