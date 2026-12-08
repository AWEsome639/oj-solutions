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
int main(){int N;scanf("%d",&N);vector<string> name(N),st(N);
 for(int i=0;i<N;i++){char b[128];scanf("%s",b);name[i]=b;scanf("%s",b);st[i]=b;}
 vector<string> res;
 for(int i=0;i<N;i++)if(st[i]=="DOWN")res.push_back(name[i]);
 for(int i=0;i<N;i++)if(st[i]=="SAME")res.push_back(name[i]);
 for(int i=0;i<N;i++)if(st[i]=="UP")res.push_back(name[i]);
 for(int i=0;i<N;i++)printf("%s\n",res[i].c_str());}
