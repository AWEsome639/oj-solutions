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
int main(){int n,m;scanf("%d %d",&n,&m);vector<string> g(n);for(int i=0;i<n;i++)cin>>g[i];
 int cuts=0;
 for(int i=0;i+1<n;i++)if(g[i]!=g[i+1])cuts++;
 for(int j=0;j+1<m;j++){
  string c1,c2;for(int i=0;i<n;i++){c1+=g[i][j];c2+=g[i][j+1];}
  if(c1!=c2)cuts++;}
 printf("%d\n",cuts);}
