#include <cstdio>
#include <vector>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
std::vector<long long> a(n),b(m);
for(int i=0;i<n;i++)scanf("%lld",&a[i]);
for(int i=0;i<m;i++)scanf("%lld",&b[i]);
std::vector<int> left(m,-1),right(m,-1);
int p=0;
for(int i=0;i<m;i++){ while(p<n && a[p]!=b[i]) p++; if(p<n){ left[i]=p; p++; } else break; }
int r=n-1;
for(int i=m-1;i>=0;i--){ while(r>=0 && a[r]!=b[i]) r--; if(r>=0){ right[i]=r; r--; } else break; }
bool ok=true;
for(int i=0;i<m;i++) if(left[i]<0||right[i]<0){ ok=false; break; }
if(ok){ for(int i=0;i<m;i++) if(left[i]<right[i]){ printf("Yes\n"); return 0; } printf("No\n"); }
else printf("No\n");
return 0;}
