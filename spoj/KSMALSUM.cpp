#include <stdio.h>
#include <stdlib.h>
int cmp(const void*a,const void*b){long long x=*(const long long*)a,y=*(const long long*)b;return (x>y)-(x<y);}
int main(){int N,K,i;while(scanf("%d",&N)==1){long long*a=(long long*)malloc((size_t)N*sizeof(long long));for(i=0;i<N;i++)scanf("%lld",&a[i]);scanf("%d",&K);qsort(a,N,sizeof(long long),cmp);long long s=0;for(i=0;i<K;i++)s+=a[i];printf("%lld\n",s);free(a);}return 0;}
