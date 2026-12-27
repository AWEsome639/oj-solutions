#include <stdio.h>
#include <stdlib.h>
int a[1000000];
int cmp(const void*x,const void*y){int u=*(const int*)x,v=*(const int*)y;return (u>v)-(u<v);}
int main(){int t,n,i;scanf("%d",&t);while(t--){scanf("%d",&n);for(i=0;i<n;i++)scanf("%d",&a[i]);qsort(a,n,sizeof(int),cmp);for(i=0;i<n;i++)printf("%d\n",a[i]);printf("\n");}return 0;}
