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
int main(){int n;scanf("%d",&n);map<long long,int> pos;
 for(int i=1;i<=n;i++){long long a;scanf("%lld",&a);pos[a]=i;}
 int Q;scanf("%d",&Q);
 while(Q--){long long m;scanf("%lld",&m);
  auto it=pos.find(m);printf("%d\n",it==pos.end()?0:it->second);}}
