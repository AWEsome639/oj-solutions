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
int main(){int N;scanf("%d",&N);vector<int> a(N+1);for(int i=1;i<=N;i++)scanf("%d",&a[i]);
 // 起点在边 N 与边 1 之间的节点
 // 向左：N, N-1, ..., 1 直到遇到 0；向右：1, 2, ..., N 直到遇到 0
 int left=0,right=0;
 for(int i=N;i>=1&&a[i]!=0;i--)left++;
 for(int i=1;i<=N&&a[i]!=0;i++)right++;
 printf("%s\n",(left%2==1||right%2==1)?"YES":"NO");}
