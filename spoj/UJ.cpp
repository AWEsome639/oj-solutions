#include <cstdio>
int main(){int N,D;while(scanf("%d%d",&N,&D)==2&&N){int a[7600]={1},l=1;for(int i=0;i<D;i++){long long r=0;for(int j=0;j<l;j++){r+=1LL*a[j]*N;a[j]=r%10;r/=10;}while(r){a[l++]=r%10;r/=10;}}for(int i=l-1;i>=0;i--)putchar(48+a[i]);puts("");}}
