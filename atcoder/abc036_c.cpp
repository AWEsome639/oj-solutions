#include <cstdio>
#include <algorithm>
using namespace std;
int a[100005],b[100005];
int main(){int n;scanf("%d",&n);for(int i=0;i<n;i++){scanf("%d",&a[i]);b[i]=a[i];}
 sort(b,b+n);int m=(int)(unique(b,b+n)-b);
 for(int i=0;i<n;i++)printf("%d\n",(int)(lower_bound(b,b+m,a[i])-b));
 return 0;}
