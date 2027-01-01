#include <bits/stdc++.h>
using namespace std;
int n; vector<long long> bit;
void add(int i){ i++; for(;i<=n;i+=i&-i) bit[i]++; }
long long sum(int i){ long long s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){ if(scanf("%d",&n)!=1) return 0; vector<int> a(n); bit.assign(n+2,0);
  for(int i=0;i<n;i++) scanf("%d",&a[i]);
  long long inv=0;
  for(int i=n-1;i>=0;i--){ inv+=sum(a[i]); add(a[i]); }
  for(int k=0;k<n;k++){ printf("%lld\n",inv); inv += (long long)(n-1-2*a[k]); }
  return 0; }
