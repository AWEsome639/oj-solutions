#include <cstdio>
#include <algorithm>
using namespace std;
long long t[10005];const long long MOD=1000000007;
int main(){int n;scanf("%d",&n);for(int i=0;i<n;i++)scanf("%lld",&t[i]);
 sort(t,t+n);long long penalty=0;long long now=0;
 for(int i=0;i<n;i++){now+=t[i];penalty+=now;}
 long long cnt=1;
 int i=0;while(i<n){int j=i;while(j<n&&t[j]==t[i])j++;
  for(int k=1;k<=j-i;k++)cnt=cnt*k%MOD;i=j;}
 printf("%lld\n%lld\n",penalty,cnt);return 0;}
