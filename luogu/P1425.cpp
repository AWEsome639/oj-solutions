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
int main(){int a,b,c,d;scanf("%d %d %d %d",&a,&b,&c,&d);
 int start=a*60+b,end=c*60+d;
 int dur=end-start;
 printf("%d %d\n",dur/60,dur%60);}
