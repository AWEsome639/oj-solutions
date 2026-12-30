#include <cstdio>
#include <cstring>
#include <string>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  char s[32];
  while(T--){
    scanf("%s", s);
    int k = strlen(s);
    ull p10 = 1; // 10^k target
    ull target = 0;
    for(int i=0;i<k;i++){ target = target*10 + (ull)(s[i]-'0'); p10 *= 10; }
    lll tk = target;
    ull x = 0, pw = 1;
    for(int i=1;i<=k;i++){
      ull pwi = pw*10;
      ull best = 0; bool found=false;
      for(int d=0; d<10; d++){
        ull cand = x + (ull)d*pw;
        lll c3 = (lll)cand*cand*cand;
        ull m = (ull)(c3 % (lll)pwi);
        // compare m with target mod pwi
        ull want = target % pwi;
        if(m == want){ best = cand; found = true; break; }
      }
      if(!found) { x = 0; break; }
      x = best; pw = pwi;
    }
    printf("%llu\n", x);
  }
  return 0;
}
