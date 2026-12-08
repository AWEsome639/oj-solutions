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
int main(){int L,M;scanf("%d %d",&L,&M);
 vector<char> cut(L+1,0);
 for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);
  if(a<0)a=0;if(b>L)b=L;for(int j=a;j<=b;j++)cut[j]=1;}
 int c=0;for(int i=0;i<=L;i++)if(!cut[i])c++;
 printf("%d\n",c);}
