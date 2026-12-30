#include <cstdio>
#include <vector>
int main(){
 int n; scanf("%d",&n);
 std::vector<int> a(n);
 for(int i=0;i<n;i++) scanf("%d",&a[i]);
 int x=a[0];
 for(int i=0;i+1<n;i++){ if(a[i]>a[i+1]){ x=a[i]; break; } }
 if(x==a[0]){ int desc=0; for(int i=0;i+1<n;i++) if(a[i]>a[i+1]) desc=1; if(!desc){ x=0; for(int i=0;i<n;i++) if(a[i]>x) x=a[i]; } }
 int first=1;
 for(int i=0;i<n;i++){ if(a[i]==x) continue; if(!first) putchar(' '); first=0; printf("%d",a[i]); }
 putchar('\n');
 return 0;
}
