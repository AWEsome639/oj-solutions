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
int main(){int n;scanf("%d",&n);vector<long long> a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
 // 答案 = min over 相邻两元素之差的绝对值？不是：区间 [L,R] 至少要含 2 个元素，
 // 因为可以取相邻两个元素，max-min = |a[i]-a[i+1]|，再大区间只会更大或相等。
 long long best=1e18;
 for(int i=0;i+1<n;i++)best=min(best,llabs(a[i]-a[i+1]));
 printf("%lld\n",best);}
