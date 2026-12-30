#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long first=0,last=0;for(int i=0;i<n;i++){long long x;scanf("%lld",&x);if(i==0)first=x;last=x;}double r=(double)(last-first)/(double)(n-1);printf("%.10f\n",r);return 0;}
