#include <cstdio>
long long a[100005];
int main(){
  int n; scanf("%d",&n);
  for(int i=0;i<n;i++) scanf("%lld",&a[i]);
  int ans=1, i=0;
  while(i<n-1){
    int j=i;
    while(j<n-1 && a[j+1]==a[j]) j++;
    if(j>=n-1) break;
    bool up = a[j+1]>a[j];
    int k=j+1;
    while(k<n-1){
      if(up ? (a[k+1]>=a[k]) : (a[k+1]<=a[k])) k++; else break;
    }
    if(k>=n-1) break;
    ans++; i=k+1;
  }
  printf("%d\n",ans);
}
