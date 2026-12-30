#include <cstdio>
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;
int main(){long long a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;long long x=(a+1)*b,y=a*(b+1);printf("%lld\n",max(x,y));return 0;}
