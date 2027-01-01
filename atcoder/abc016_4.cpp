#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct P{ll x,y;};
static ll cross(const P&a,const P&b,const P&c){
  return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x); }
int main(){ ll ax,ay,bx,by; cin>>ax>>ay>>bx>>by; int N; cin>>N;
  vector<P> p(N); for(auto&q:p) cin>>q.x>>q.y;
  P A{ax,ay},B{bx,by};
  int cnt=0;
  for(int i=0;i<N;i++){
    P c=p[i], d=p[(i+1)%N];
    ll o1=cross(A,B,c), o2=cross(A,B,d);
    ll o3=cross(c,d,A), o4=cross(c,d,B);
    if(o1*o2<0 && o3*o4<0) cnt++;
  }
  cout<<cnt/2+1<<endl;
  return 0; }
