#include <cstdio>
#include <algorithm>
struct T{ long long a,b; };
T v[200005];
bool cmp(const T&x,const T&y){ return x.b<y.b; }
int main(){
  int n; scanf("%d",&n);
  for(int i=0;i<n;i++) scanf("%lld %lld",&v[i].a,&v[i].b);
  std::sort(v,v+n,cmp);
  long long t=0; bool ok=true;
  for(int i=0;i<n;i++){ t+=v[i].a; if(t>v[i].b){ ok=false; break; } }
  printf("%s\n", ok?"Yes":"No");
}
