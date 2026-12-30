#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    long long N;int K,M;
    if(scanf("%lld %d %d",&N,&K,&M)!=3) break;
    vector<long long> Li(K),Ci(K);
    for(int i=0;i<K;i++) scanf("%lld %lld",&Li[i],&Ci[i]);
    vector<long long> s(M),e(M),w(M);
    for(int i=0;i<M;i++) scanf("%lld %lld %lld",&s[i],&e[i],&w[i]);
    vector<long long> b; b.push_back(1);
    long long pos=1;
    for(int i=0;i<K;i++){ pos+=Li[i]; if(pos<=N) b.push_back(pos); }
    for(int i=0;i<M;i++){ b.push_back(s[i]); if(e[i]+1<=N) b.push_back(e[i]+1); }
    sort(b.begin(),b.end()); b.erase(unique(b.begin(),b.end()),b.end());
    vector<pair<long long,long long> > evs;
    for(int i=0;i<M;i++){ evs.push_back(make_pair(s[i],w[i])); evs.push_back(make_pair(e[i]+1,-w[i])); }
    sort(evs.begin(),evs.end());
    long long over=0,filled=0,add=0; size_t ep=0;
    int gi=0; long long gend = K>0?Li[0]:N;
    for(size_t j=0;j<b.size();j++){
      long long st=b[j];
      long long en=(j+1<b.size())?b[j+1]-1:N;
      while(ep<evs.size()&&evs[ep].first<=st){ add+=evs[ep].second; ep++; }
      while(gi<K&&st>gend){ gi++; if(gi<K) gend+=Li[gi]; }
      long long c=Ci[gi];
      long long L=en-st+1;
      long long d=add-c;
      if(d>=0){ filled+=L; over+=L*d; }
      else { long long k=over/(-d); if(k>L)k=L; filled+=k; over+=L*d; if(over<0)over=0; }
    }
    printf("%lld %lld\n",over,filled);
  }
  return 0;
}
