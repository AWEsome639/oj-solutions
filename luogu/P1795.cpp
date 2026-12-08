#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int main(){int N;scanf("%d",&N);
 while(N--){long long a;scanf("%lld",&a);
  // 找最小的 k 使 k(k+1)/2 >= a
  long long lo=1,hi=2000000000LL;
  while(lo<hi){long long mid=(lo+hi)/2;
   if(mid*(mid+1)/2>=a)hi=mid;else lo=mid+1;}
  long long k=lo;
  long long start=k*(k-1)/2+1; // 第 k 个数 A_k = 1 后面 k-1 个 0 的起始位置
  long long off=a-start;       // 0-based 偏移
  printf("%d\n", off==0?1:0);}}
