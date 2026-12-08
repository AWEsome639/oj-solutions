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
int main(){int n,k;scanf("%d %d",&n,&k);string s;cin>>s;
 vector<string> g(n,string(n,'.'));
 int x=n/2,y=n/2;
 for(size_t t=0;t<s.size();t++){
  char c=s[t];
  if(c=='L'){if(y-1>=0)y--;}
  else if(c=='R'){if(y+1<n)y++;}
  else if(c=='U'){if(x-1>=0)x--;}
  else if(c=='D'){if(x+1<n)x++;}
  else{
   for(int i=0;i<n;i++)for(int j=0;j<n;j++)
    if(abs(i-x)+abs(j-y)<k)g[i][j]=c;}}
 for(int i=0;i<n;i++)printf("%s\n",g[i].c_str());}
