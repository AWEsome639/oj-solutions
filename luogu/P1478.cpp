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
int main(){int n,s,a,b;scanf("%d %d %d %d",&n,&s,&a,&b);
 int lim=a+b;vector<int> cost;
 for(int i=0;i<n;i++){int x,y;scanf("%d %d",&x,&y);if(x<=lim)cost.push_back(y);}
 sort(cost.begin(),cost.end());
 int cnt=0;
 for(size_t i=0;i<cost.size();i++){if(cost[i]>s)break;s-=cost[i];cnt++;}
 printf("%d\n",cnt);}
