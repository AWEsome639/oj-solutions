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
int n,m;static long long a[85][85];static __int128 f[85][85];static __int128 pw2[85];
static void prt(__int128 x){
 if(x==0){printf("0\n");return;}
 char b[64];int p=63;b[p]=0;
 while(x){b[--p]=(char)('0'+(int)(x%10));x/=10;}
 printf("%s\n",b+p);}
int main(){scanf("%d %d",&n,&m);
 for(int i=0;i<n;i++)for(int j=0;j<m;j++)scanf("%lld",&a[i][j]);
 pw2[0]=1;for(int i=1;i<=m;i++)pw2[i]=pw2[i-1]*2;
 __int128 total=0;
 for(int i=0;i<n;i++){
  for(int l=0;l<m;l++)for(int r=0;r<m;r++)f[l][r]=0;
  for(int len=1;len<=m;len++){
   __int128 coef=pw2[m-len+1];
   for(int l=0;l+len-1<m;l++){int r=l+len-1;
    __int128 v1=(l+1<=r?f[l+1][r]:0)+(l<=r?(__int128)a[i][l]*coef:0);
    __int128 v2=(l<=r-1?f[l][r-1]:0)+(l<=r?(__int128)a[i][r]*coef:0);
    f[l][r]=v1>v2?v1:v2;}}
  total+=f[0][m-1];}
 prt(total);}
