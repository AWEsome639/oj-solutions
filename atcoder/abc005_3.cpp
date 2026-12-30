#include <cstdio>
#include <vector>
using namespace std;
int main(){int T,n,m;
if(scanf("%d %d",&T,&n)!=2)return 0;
vector<int>A(n);for(int i=0;i<n;i++)scanf("%d",&A[i]);
if(scanf("%d",&m)!=1)return 0;
vector<int>B(m);for(int i=0;i<m;i++)scanf("%d",&B[i]);
int p=0;bool ok=true;
for(int i=0;i<m;i++){
 while(p<n&&(A[p]<B[i]-T||A[p]>B[i]))p++;
 if(p>=n){ok=false;break;}
 p++;}
printf("%s\n",ok?"yes":"no");
return 0;}
