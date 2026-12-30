#include <cstdio>
#include <vector>
using namespace std;
int N;
int d[305][305];
vector<long long> ans;
bool runCase(const vector<int>& v, size_t& p){
  if(p>=v.size()) return false;
  int n=v[p];
  if(n<2||n>300) return false;
  p++;
  if(p+(size_t)n*n>v.size()) return false;
  for(int i=0;i<n;i++) for(int j=0;j<n;j++) d[i][j]=v[p++];
  if(p>=v.size()) return false;
  // initial closure (no-op if the given matrix is already a metric closure)
  for(int m=0;m<n;m++) for(int i=0;i<n;i++){ int x=d[i][m]; for(int j=0;j<n;j++){ int y=x+d[m][j]; if(y<d[i][j]) d[i][j]=y; } }
  int k=v[p];
  if(k<0||k>300) return false;
  p++;
  if(p+(size_t)3*k>v.size()) return false;
  for(int t=0;t<k;t++){
    int a=v[p++],b=v[p++],c=v[p++];
    --a;--b;
    if(a<0||b<0||a>=n||b>=n) return false;
    if(c<d[a][b]) d[a][b]=d[b][a]=c;
    int ms[2]={a,b};
    for(int q=0;q<2;q++){
      int m=ms[q];
      for(int i=0;i<n;i++){
        int dim=d[i][m];
        for(int j=0;j<n;j++){
          int val=dim+d[m][j];
          if(val<d[i][j]) d[i][j]=val;
        }
      }
    }
    long long s=0;
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) s+=d[i][j];
    ans.push_back(s);
  }
  return true;
}
int main(){
  vector<int> v;
  int x;
  while(scanf("%d",&x)==1) v.push_back(x);
  if(v.empty()) return 0;
  // A: single case consuming all
  {
    size_t p=0; bool ok=runCase(v,p);
    if(ok && p==v.size()){
      for(size_t i=0;i<ans.size();i++) printf("%lld\n",ans[i]);
      return 0;
    }
  }
  // B: T then T cases
  ans.clear();
  {
    size_t p=1; bool ok=true;
    int T=v[0];
    if(T>=1 && T<=200){
      for(int t=0;t<T && ok;t++) ok=runCase(v,p);
      if(ok && p==v.size()){
        for(size_t i=0;i<ans.size();i++) printf("%lld\n",ans[i]);
        return 0;
      }
    }
  }
  // C: cases until EOF
  ans.clear();
  {
    size_t p=0; bool ok=true;
    while(p<v.size() && ok) ok=runCase(v,p);
    if(ok && p==v.size()){
      for(size_t i=0;i<ans.size();i++) printf("%lld\n",ans[i]);
      return 0;
    }
  }
  // fallback: single case with trailing junk ignored
  ans.clear();
  {
    size_t p=0; runCase(v,p);
    for(size_t i=0;i<ans.size();i++) printf("%lld\n",ans[i]);
  }
  return 0;
}
