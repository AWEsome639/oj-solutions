#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;int a[105];for(int i=0;i<n;i++)if(scanf("%d",&a[i])!=1)return 0;int ans=0,i=0;while(i<n-1){if(a[i]==a[i+1]){ans++;i+=2;}else i++;}printf("%d\n",ans);return 0;}
