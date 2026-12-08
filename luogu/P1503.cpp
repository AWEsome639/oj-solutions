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
int main(){int n,m;scanf("%d %d",&n,&m);
 set<int> dead;vector<int> stk;
 while(m--){char op[4];scanf("%s",op);
  if(op[0]=='D'){int x;scanf("%d",&x);dead.insert(x);stk.push_back(x);}
  else if(op[0]=='R'){if(!stk.empty()){int x=stk.back();stk.pop_back();dead.erase(x);}}
  else{int x;scanf("%d",&x);
   if(dead.count(x)){printf("0\n");continue;}
   auto it=dead.lower_bound(x);
   int r=(it==dead.end())?n+1:*it;
   int l=1;
   if(it!=dead.begin()){--it;l=*it+1;}
   printf("%d\n",r-l);}}}
