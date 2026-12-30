#include <cstdio>
int main(){int n;scanf("%d",&n);int a[85];for(int i=0;i<n;i++)scanf("%d",&a[i]);long long money=1000;for(int i=0;i+1<n;i++){if(a[i]<a[i+1]){long long k=money/a[i];money=money-k*a[i]+k*a[i+1];}}printf("%lld\n",money);return 0;}
