#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
ll parseAng(const char* s){
  ll w=0; int i=0;
  while(s[i]&&s[i]!='.') { w=w*10+(s[i]-'0'); i++; }
  ll fr=0, mul=100000;
  if(s[i]=='.'){ i++; for(int k=0;k<6;k++){ int d=s[i]?(s[i]-'0'):0; if(d<0||d>9) d=0; fr+=d*mul; mul/=10; if(s[i]) i++; } }
  return w*1000000+fr;
}
ll gcdll(ll a, ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }
char buf[64];
int main(){
  int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
  ll g=180000000LL;
  for(int i=0;i<N;i++){ scanf("%63s",buf); g=gcdll(g,parseAng(buf)); }
  for(int i=0;i<K;i++){ scanf("%63s",buf); ll q=parseAng(buf); printf("%s\n", (g&&q%g==0)?"YES":"NO"); }
  return 0;
}
