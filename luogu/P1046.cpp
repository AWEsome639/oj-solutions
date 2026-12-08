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
int main(){int h[10],reach;for(int i=0;i<10;i++)scanf("%d",&h[i]);
 scanf("%d",&reach);int lim=reach+30,c=0;
 for(int i=0;i<10;i++)if(h[i]<=lim)c++;
 printf("%d\n",c);}
