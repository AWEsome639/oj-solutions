#include <cstdio>
int main(){int n;scanf("%d",&n);static long long a[105];long long tot=0;for(int i=0;i<n;i++){scanf("%lld",a+i);tot+=a[i];}if(tot%n){printf("-1\n");return 0;}long long t=tot/n,pre=0;int c=0;for(int i=0;i<n-1;i++){pre+=a[i];if(pre==t*(i+1))c++;}printf("%d\n",(n-1)-c);return 0;}
