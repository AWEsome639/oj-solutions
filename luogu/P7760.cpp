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
int main(){int N,X;scanf("%d %d",&N,&X);
 long long total=0;
 for(int i=0;i<N;i++){long long p1,p2;scanf("%lld %lld",&p1,&p2);
  if(llabs(p1-p2)<=X)total+=max(p1,p2);
  else{long long p3;scanf("%lld",&p3);total+=p3;}}
 printf("%lld\n",total);}
