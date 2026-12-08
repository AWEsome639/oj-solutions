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
 sort(a.rbegin(),a.rend());
 long long total=0;
 for(int i=0;i<n;i+=3){total+=a[i];if(i+1<n)total+=a[i+1];}
 printf("%lld\n",total);}
