#include <cstdio>
#include <vector>
#include <algorithm>
#include <climits>
#include <cstdlib>
typedef long long ll;
static const ll INF = (ll)4e18;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  std::vector<ll> g[3];
  for(int i=0;i<2*N;i++){ ll a; char c[8]; if(scanf("%lld %s",&a,c)!=2) return 0;
    int id = (c[0]=='R')?0:((c[0]=='G')?1:2); g[id].push_back(a); }
  for(int i=0;i<3;i++) std::sort(g[i].begin(),g[i].end());
  int odd[2], no=0;
  for(int i=0;i<3;i++) if(g[i].size()%2) odd[no++]=i;
  if(no==0){ printf("0\n"); return 0; }
  int A=odd[0], B=odd[1], C=3-A-B;
  std::vector<ll> &X=g[A], &Y=g[B], &Z=g[C];
  ll ans = INF;
  { size_t i=0,j=0;
    while(i<X.size()&&j<Y.size()){ ll d=std::abs(X[i]-Y[j]); if(d<ans) ans=d;
      if(X[i]<Y[j]) i++; else j++; } }
  if(Z.size()>=2){
    size_t n=Z.size();
    // for each z, nearest x and nearest y
    std::vector<ll> dx(n,INF), dy(n,INF);
    for(size_t k=0;k<n;k++){
      size_t p=std::lower_bound(X.begin(),X.end(),Z[k])-X.begin();
      if(p<X.size()) dx[k]=std::min(dx[k],std::abs(X[p]-Z[k]));
      if(p>0) dx[k]=std::min(dx[k],std::abs(X[p-1]-Z[k]));
      size_t q=std::lower_bound(Y.begin(),Y.end(),Z[k])-Y.begin();
      if(q<Y.size()) dy[k]=std::min(dy[k],std::abs(Y[q]-Z[k]));
      if(q>0) dy[k]=std::min(dy[k],std::abs(Y[q-1]-Z[k]));
    }
    size_t i1=0,i2=n,j1=0,j2=n;
    for(size_t k=0;k<n;k++){ if(dx[k]<(i1<n?dx[i1]:INF)){ i2=i1; i1=k; } else if(i2>=n||dx[k]<(i2<n?dx[i2]:INF)) i2=k; }
    for(size_t k=0;k<n;k++){ if(dy[k]<(j1<n?dy[j1]:INF)){ j2=j1; j1=k; } else if(j2>=n||dy[k]<(j2<n?dy[j2]:INF)) j2=k; }
    if(i1<n&&j1<n){
      ll cand;
      if(i1!=j1) cand=dx[i1]+dy[j1];
      else { cand=INF; if(i2<n) cand=std::min(cand,dx[i2]+dy[j1]); if(j2<n) cand=std::min(cand,dx[i1]+dy[j2]); }
      if(cand<ans) ans=cand;
    }
  }
  printf("%lld\n",ans); return 0;
}
