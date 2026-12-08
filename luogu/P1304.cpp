// P1304 哥德巴赫猜想：对 4..N 的每个偶数，输出 = 第一个加数最小的两个质数之和
#include <bits/stdc++.h>
using namespace std;
int main(){ int N; if(scanf("%d",&N)!=1) return 0;
  vector<char> comp(N+1,0);
  vector<char> isP(N+1,1); if(N>=0) isP[0]=0; if(N>=1) isP[1]=0;
  for(int i=2;i<=N;i++) if(!comp[i]){ for(long long j=1LL*i*i;j<=N;j+=i) comp[j]=1; }
  for(int i=2;i<=N;i++) if(!comp[i]) isP[i]=1; else isP[i]=0;
  for(int x=4;x<=N;x+=2){
    for(int a=2;a<=x/2;a++){
      if(isP[a] && isP[x-a]){ printf("%d=%d+%d\n", x, a, x-a); break; }
    }
  }
  return 0; }
