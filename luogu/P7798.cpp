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
int main(){int N;long long C;scanf("%d %lld",&N,&C);vector<long long> w(N);
 for(int i=0;i<N;i++)scanf("%lld",&w[i]);
 int best=0;
 for(int s=0;s<N;s++){ // 枚举起点
  long long sum=0;int cnt=0;
  for(int i=s;i<N;i++){if(sum+w[i]<=C){sum+=w[i];cnt++;}}
  if(cnt>best)best=cnt;}
 printf("%d\n",best);}
