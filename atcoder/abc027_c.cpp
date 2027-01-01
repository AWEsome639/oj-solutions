#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;
int main(){ ull N; if(!(cin>>N)) return 0;
  if(N==1){ cout<<"Aoki"<<endl; return 0; }
  int d=0; { ull t=N; while(t){ d++; t>>=1; } }
  int rem=d-2;
  bool deciderIsP1 = ((d-1)%2==1);
  bool moverIsA = !deciderIsP1;
  map<tuple<ull,int,int>,bool> memo;
  function<bool(ull,int,bool)> f = [&](ull p,int r,bool isA)->bool{
    if(r==0) return (lll)2*(lll)p > (lll)N;
    lll base=(lll)p<<r;
    lll lo2=(lll)2*base;
    lll hi2=(lll)2*(base + (((lll)1<<r)-1));
    if(lo2 > (lll)N) return true;
    if(hi2 <= (lll)N) return false;
    auto key=make_tuple(p,r,(int)isA);
    auto it=memo.find(key); if(it!=memo.end()) return it->second;
    bool res;
    if(isA) res = f(p*2,r-1,false) || f(p*2+1,r-1,false);
    else res = f(p*2,r-1,true) && f(p*2+1,r-1,true);
    memo[key]=res; return res;
  };
  bool awin=f(1,rem,moverIsA);
  bool winnerIsP1 = awin ? !deciderIsP1 : deciderIsP1;
  cout<<(winnerIsP1?"Takahashi":"Aoki")<<endl;
  return 0; }
