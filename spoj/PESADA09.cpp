#include <stdio.h>
int a[105],n;
int h(int i){int l,r;if(i>=n||a[i]==-1)return 0;l=h(2*i+1);r=h(2*i+2);return 1+(l>r?l:r);}
int chk(int i){int l,r;if(i>=n||a[i]==-1)return 1;l=h(2*i+1);r=h(2*i+2);return (l-r<=1&&r-l<=1)&&chk(2*i+1)&&chk(2*i+2);}
int main(){int t,i;scanf("%d",&t);while(t--){scanf("%d",&n);for(i=0;i<n;i++)scanf("%d",&a[i]);puts(chk(0)?"T":"F");}return 0;}
