#include <cstdio>
int main(){int n;scanf("%d",&n);int a[128];for(int i=0;i<n;i++)scanf("%d",&a[i]);int c=0;
for(int i=0;i+2<n;i++)if(a[i]<a[i+1]&&a[i+1]>a[i+2])c++;printf("%d\n",c);return 0;}
