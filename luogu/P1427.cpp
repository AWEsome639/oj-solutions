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
int main(){vector<long long> a;long long x;
 while(scanf("%lld",&x)==1){if(x==0)break;a.push_back(x);}
 for(int i=(int)a.size()-1;i>=0;i--)printf("%lld%c",a[i],(i==0)?'\n':' ');}
