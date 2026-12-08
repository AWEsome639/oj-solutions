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
static long long g(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){long long a,b,c,d;
 if(scanf("%lld/%lld",&a,&b)!=2)return 0;
 if(scanf("%lld/%lld",&c,&d)!=2)return 0;
 long long num=a*c,den=b*d;
 long long gg=g(num,den);num/=gg;den/=gg;
 // 表中第 i 行第 j 列 = i/j → 列号 = den, 行号 = num
 printf("%lld %lld\n",den,num);}
