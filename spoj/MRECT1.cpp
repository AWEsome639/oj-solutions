#include <cstdio>
#include <vector>
#include <algorithm>
#include <unordered_set>
using namespace std;
typedef long long ll;
static int X[300005], Y[300005];
static ll key[300005];
int main(){
  int n; if(scanf("%d",&n)!=1) return 0;
  vector<pair<int,int> > pts(n);
  unordered_set<ll> S; S.reserve(n*2+10);
  for(int i=0;i<n;i++){ scanf("%d %d",&X[i],&Y[i]); pts[i]=make_pair(X[i],Y[i]); S.insert(((ll)X[i]<<32)|(unsigned)Y[i]); }
  // group by x
  vector<pair<int,int> > bx=pts; sort(bx.begin(),bx.end());
  vector<int> xs; vector<int> xsStart; 
  for(int i=0;i<n;i++){ if(xs.empty()||xs.back()!=bx[i].first){ xs.push_back(bx[i].first); xsStart.push_back(i);} }
  vector<int> ysOf(bx.size()); for(int i=0;i<n;i++) ysOf[i]=bx[i].second;
  // group by y
  vector<pair<int,int> > by(n); for(int i=0;i<n;i++) by[i]=make_pair(Y[i],X[i]); sort(by.begin(),by.end());
  vector<int> ys; vector<int> ysStart;
  for(int i=0;i<n;i++){ if(ys.empty()||ys.back()!=by[i].first){ ys.push_back(by[i].first); ysStart.push_back(i);} }
  vector<int> xsOf(n); for(int i=0;i<n;i++) xsOf[i]=by[i].second;
  auto cntX=[&](int xv,int y1,int y2)->int{
    int idx=lower_bound(xs.begin(),xs.end(),xv)-xs.begin();
    if(idx>=(int)xs.size()||xs[idx]!=xv) return 0;
    int st=xsStart[idx], en=(idx+1<(int)xsStart.size()?xsStart[idx+1]:n);
    int lo=lower_bound(ysOf.begin()+st, ysOf.begin()+en, y1)-ysOf.begin();
    int hi=upper_bound(ysOf.begin()+st, ysOf.begin()+en, y2)-ysOf.begin();
    return hi-lo;
  };
  auto cntY=[&](int yv,int x1,int x2)->int{
    int idx=lower_bound(ys.begin(),ys.end(),yv)-ys.begin();
    if(idx>=(int)ys.size()||ys[idx]!=yv) return 0;
    int st=ysStart[idx], en=(idx+1<(int)ysStart.size()?ysStart[idx+1]:n);
    int lo=lower_bound(xsOf.begin()+st, xsOf.begin()+en, x1)-xsOf.begin();
    int hi=upper_bound(xsOf.begin()+st, xsOf.begin()+en, x2)-xsOf.begin();
    return hi-lo;
  };
  int P; scanf("%d",&P);
  while(P--){
    int x1,y1,x2,y2; scanf("%d %d %d %d",&x1,&y1,&x2,&y2);
    int A=cntX(x1,y1,y2)+cntX(x2,y1,y2);
    int B=cntY(y1,x1,x2)+cntY(y2,x1,x2);
    int C=0;
    int cx[2]={x1,x2}, cy[2]={y1,y2};
    for(int a=0;a<2;a++) for(int b=0;b<2;b++) if(S.count(((ll)cx[a]<<32)|(unsigned)cy[b])) C++;
    printf("%d\n", A+B-C);
  }
  return 0;
}
