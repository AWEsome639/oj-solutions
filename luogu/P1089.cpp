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
int main(){int cur=0,saved=0;
 for(int m=1;m<=12;m++){int bud;scanf("%d",&bud);
  cur+=300;
  if(cur<bud){printf("%d\n",-m);return 0;}
  cur-=bud;
  if(cur>=100){int h=cur/100*100;saved+=h;cur-=h;}}
 printf("%d\n",cur+saved+ (int)(saved*0.2));}
