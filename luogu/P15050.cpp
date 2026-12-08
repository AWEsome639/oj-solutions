// P15050 [UOI 2023 II Stage] Pixel snail：k 阶像素蜗牛需要涂的格子数
// 构成：k×k 方框周长 (4k-4) + 方框外一圈 (4k+4) + 右下角"桥"格 (1) + 起点格 (1)
// ⇒ 总数 = 8k + 2
#include <bits/stdc++.h>
using namespace std;
int main(){ long long k; if(scanf("%lld",&k)!=1) return 0;
  printf("%lld\n", 8*k+2);
  return 0; }
