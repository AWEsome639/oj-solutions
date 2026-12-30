#include <cstdio>
#include <algorithm>
#include <vector>
#include <cmath>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 std::vector<long long> L,R;L.reserve(N);R.reserve(N);
 for(int i=0;i<N;i++){long long a;scanf("%lld",&a);if(a<0)L.push_back(-a);else R.push_back(a);}
 std::sort(L.begin(),L.end());std::sort(R.begin(),R.end());
 long long cur=0,tot=0;size_t ia=0,ib=0;
 while(ia<L.size()||ib<R.size()){
  long long dl=1e18,dr=1e18;
  if(ia<L.size())dl=std::llabs(cur+L[ia]);
  if(ib<R.size())dr=std::llabs(cur-R[ib]);
  if(dl<=dr){tot+=dl;cur=-L[ia];ia++;}else{tot+=dr;cur=R[ib];ib++;}
 }
 printf("%lld\n",tot);return 0;}
