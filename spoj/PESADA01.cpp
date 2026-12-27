#include <stdio.h>
#include <stdlib.h>
int cmp(const void*a,const void*b){int x=*(const int*)a,y=*(const int*)b;return (x>y)-(x<y);}
int main(){int t,n,i;scanf("%d",&t);while(t--){scanf("%d",&n);int*a=(int*)malloc((size_t)(n>0?n:1)*sizeof(int));for(i=0;i<n;i++)scanf("%d",&a[i]);qsort(a,n,sizeof(int),cmp);for(i=0;i<n;i++)printf("%d\n",a[i]);printf("\n");free(a);}return 0;}
