#include <cstdio>
#include <algorithm>
using namespace std;
int main(){int n;long long H;scanf("%d %lld",&n,&H);
 long long mx=0;long long b[100005];
 for(int i=0;i<n;i++){long long a,bb;scanf("%lld %lld",&a,&bb);if(a>mx)mx=a;b[i]=bb;}
 sort(b,b+n);
 long long cnt=0;int i=n-1;
 while(H>0&&i>=0&&b[i]>mx){H-=b[i];cnt++;i--;}
 if(H>0)cnt+=(H+mx-1)/mx;
 printf("%lld\n",cnt);return 0;}
