#include <cstdio>
static int a[1000005], mn[1000005], mx[1000005], dq[1000005];
int main(){int n,m,c; if(scanf("%d %d %d",&n,&m,&c)!=3) return 0;
 for(int i=0;i<n;i++) scanf("%d",&a[i]);
 int h=0,t=0;
 for(int i=0;i<n;i++){ while(h<t && a[dq[t-1]]>=a[i]) t--; dq[t++]=i; if(dq[h]<=i-m) h++; if(i>=m-1) mn[i-m+1]=a[dq[h]]; }
 h=0;t=0;
 for(int i=0;i<n;i++){ while(h<t && a[dq[t-1]]<=a[i]) t--; dq[t++]=i; if(dq[h]<=i-m) h++; if(i>=m-1) mx[i-m+1]=a[dq[h]]; }
 int cnt=0;
 for(int s=0;s+m<=n;s++){ if((long long)mx[s]-mn[s]<=c){ printf("%d\n",s+1); cnt++; } }
 if(!cnt) printf("NONE\n");
 return 0;}
