#include <cstdio>
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;
#include <vector>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;vector<long long> v;for(int i=0;i<63;i++)if((n>>i)&1LL)v.push_back(1LL<<i);printf("%d\n",(int)v.size());for(long long x:v)printf("%lld\n",x);return 0;}
