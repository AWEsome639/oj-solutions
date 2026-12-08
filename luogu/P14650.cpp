// P14650 [POI 2025/2026 #1] 菜鸟健身房：用 3kg 与 8kg 的杠铃片能否凑出总重 n
// n = 3a + 8b (a,b >= 0)。因为 3*8 = 8*3 = 24 是周期，b 只需试 0..2
#include <bits/stdc++.h>
using namespace std;
int main(){ long long n; if(scanf("%lld",&n)!=1) return 0;
  for(long long b=0;b<=2 && 8*b<=n;b++){
    if((n-8*b)%3==0){ printf("TAK\n"); return 0; }
  }
  printf("NIE\n");
  return 0; }
