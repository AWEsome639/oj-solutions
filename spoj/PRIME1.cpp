#include <bits/stdc++.h>
using namespace std;
int main(){
 int t;scanf("%d",&t);
 const int LIM=31623; vector<bool> comp(LIM+1,false); vector<int> pr;
 for(int i=2;i<=LIM;i++) if(!comp[i]){pr.push_back(i); for(long long j=1LL*i*i;j<=LIM;j+=i) comp[j]=true;}
 while(t--){
  long long m,n;scanf("%lld %lld",&m,&n);
  vector<bool> is(n-m+1,true);
  for(int p:pr){ if(1LL*p*p>n) break; long long st=max(1LL*p*p, ((m+p-1)/p)*p); for(long long j=st;j<=n;j+=p) is[j-m]=false; }
  if(m==1) is[0]=false;
  for(long long i=m;i<=n;i++) if(is[i-m]) printf("%lld\n", i);
  printf("\n");
 }
 return 0;
}
