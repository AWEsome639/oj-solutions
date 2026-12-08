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
int main(){int n,caseNo=0;
 while(scanf("%d",&n)==1&&n){
  vector<string> name(n);map<string,int> id;
  for(int i=0;i<n;i++){char b[128];scanf("%s",b);name[i]=b;id[b]=i;}
  int m;scanf("%d",&m);
  vector<vector<double> > r(n,vector<double>(n,0));
  for(int i=0;i<n;i++)r[i][i]=1.0;
  for(int i=0;i<m;i++){char a[128],b[128];double x;scanf("%s %lf %s",a,&x,b);
   r[id[a]][id[b]]=x;}
  for(int k=0;k<n;k++)for(int i=0;i<n;i++)if(r[i][k]>0)for(int j=0;j<n;j++)if(r[k][j]>0)
   if(r[i][k]*r[k][j]>r[i][j])r[i][j]=r[i][k]*r[k][j];
  bool ok=false;
  for(int i=0;i<n;i++)if(r[i][i]>1.0+1e-9){ok=true;break;}
  printf("Case %d: %s\n",++caseNo,ok?"Yes":"No");}}
