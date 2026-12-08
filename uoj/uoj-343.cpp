// UOJ #343  【清华集训2017】避难所
// Route: conclusion problem. For b>=131, x=floor(sqrt(b))+1 ((x-1)^2<=b<x^2),
// y=floor(cbrt(b)) (y^3<=b<(y+1)^3), n=(x*y,x*y,x*y); greedy rebuilds (y^3,x,x,x)
// -> 4 digits > 3 digits. For b<=130 brute-force witnesses of form {x,x,y}/{x,y,y}
// are TABULATED below; -1 only for b in {2..8,10,11,12,16}.
#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;
static const ull PMAX = 1000000000000000000ULL;

static const int NEGTAB[] = {2,3,4,5,6,7,8,10,11,12,16};
struct Entry { int b,k; ull d[4]; };
static const Entry TB[] = {
  {9,3,{2,6,6}},
  {13,3,{2,9,10}},
  {14,3,{2,9,10}},
  {15,3,{2,9,10}},
  {17,3,{2,12,14}},
  {18,3,{2,12,14}},
  {19,3,{2,12,14}},
  {20,3,{2,12,14}},
  {21,3,{2,12,14}},
  {22,3,{2,15,15}},
  {23,3,{2,15,15}},
  {24,3,{2,15,15}},
  {25,3,{2,15,15}},
  {26,3,{2,15,18}},
  {27,3,{2,15,18}},
  {28,3,{2,18,22}},
  {29,3,{2,18,22}},
  {30,3,{2,18,22}},
  {31,3,{2,18,22}},
  {32,3,{2,18,22}},
  {33,3,{2,18,22}},
  {34,3,{2,20,28}},
  {35,3,{2,20,28}},
  {36,3,{2,21,26}},
  {37,3,{2,21,26}},
  {38,3,{2,21,26}},
  {39,3,{2,21,26}},
  {40,3,{2,25,27}},
  {41,3,{2,25,27}},
  {42,3,{2,25,27}},
  {43,3,{2,25,27}},
  {44,3,{2,25,27}},
  {45,3,{2,25,27}},
  {46,3,{2,27,34}},
  {47,3,{2,27,34}},
  {48,3,{2,27,34}},
  {49,3,{2,27,34}},
  {50,3,{2,27,34}},
  {51,3,{2,27,34}},
  {52,3,{2,30,38}},
  {53,3,{2,30,38}},
  {54,3,{2,30,38}},
  {55,3,{2,30,38}},
  {56,3,{2,30,38}},
  {57,3,{2,30,38}},
  {58,3,{2,33,42}},
  {59,3,{2,33,42}},
  {60,3,{2,33,42}},
  {61,3,{2,33,42}},
  {62,3,{2,33,42}},
  {63,3,{2,33,42}},
  {64,3,{2,35,39}},
  {65,3,{2,35,39}},
  {66,3,{2,36,46}},
  {67,3,{2,36,46}},
  {68,3,{2,36,46}},
  {69,3,{2,36,46}},
  {70,3,{2,40,60}},
  {71,3,{2,40,60}},
  {72,3,{2,40,60}},
  {73,3,{2,40,60}},
  {74,3,{2,40,60}},
  {75,3,{2,40,60}},
  {76,3,{2,42,66}},
  {77,3,{2,42,66}},
  {78,3,{2,45,51}},
  {79,3,{2,45,51}},
  {80,3,{2,45,51}},
  {81,3,{2,45,51}},
  {82,3,{2,45,51}},
  {83,3,{2,45,51}},
  {84,3,{2,45,51}},
  {85,3,{2,45,51}},
  {86,3,{2,45,58}},
  {87,3,{2,45,58}},
  {88,3,{2,48,62}},
  {89,3,{2,48,62}},
  {90,3,{2,48,62}},
  {91,3,{2,48,62}},
  {92,3,{2,48,62}},
  {93,3,{2,48,62}},
  {94,3,{2,50,76}},
  {95,3,{2,50,76}},
  {96,3,{2,51,66}},
  {97,3,{2,51,66}},
  {98,3,{2,51,66}},
  {99,3,{2,51,66}},
  {100,3,{2,55,84}},
  {101,3,{2,55,84}},
  {102,3,{2,55,84}},
  {103,3,{2,55,84}},
  {104,3,{2,55,84}},
  {105,3,{2,55,84}},
  {106,3,{2,57,74}},
  {107,3,{2,57,74}},
  {108,3,{2,57,74}},
  {109,3,{2,57,74}},
  {110,3,{2,57,74}},
  {111,3,{2,57,74}},
  {112,3,{2,60,92}},
  {113,3,{2,60,92}},
  {114,3,{2,60,92}},
  {115,3,{2,60,92}},
  {116,3,{2,63,82}},
  {117,3,{2,63,82}},
  {118,3,{2,63,82}},
  {119,3,{2,63,82}},
  {120,3,{2,63,82}},
  {121,3,{2,63,82}},
  {122,3,{2,63,82}},
  {123,3,{2,63,82}},
  {124,3,{2,65,75}},
  {125,3,{2,65,75}},
  {126,3,{2,66,86}},
  {127,3,{2,66,86}},
  {128,3,{2,66,86}},
  {129,3,{2,66,86}},
  {130,3,{2,70,95}},
};
static const int TBN = (int)(sizeof(TB)/sizeof(TB[0]));
struct GFac { ull pv[16]; int ex[16]; int n; };
static GFac G; static int Bg; static ull bestDiv;
static void dfsDiv(int i, ull cur){
  if(i==G.n){ if(cur>=2 && cur>bestDiv) bestDiv=cur; return; }
  ull q=G.pv[i], pw=1; int e=G.ex[i];
  for(int j=0;j<=e;j++){
    if(cur > (ull)Bg/pw) break;
    dfsDiv(i+1, cur*pw);
    if(pw > (ull)Bg/q) break;
    pw*=q;
  }
}
static void divBy(ull d){
  for(int i=0;i<G.n;i++) while(d%G.pv[i]==0){ d/=G.pv[i]; G.ex[i]--; }
}
// greedy digits (ascending) of the digit-product of v^3, max digit Bg. false if invalid.
static bool greedyDigits(ull v, int b, vector<ull>& out){
  out.clear(); Bg=b-1;
  ull n=v; G.n=0;
  for(ull d=2; d*d<=n; ++d) if(n%d==0){ int c=0; while(n%d==0){n/=d;c++;} G.pv[G.n]=d; G.ex[G.n]=3*c; G.n++; }
  if(n>1){ G.pv[G.n]=n; G.ex[G.n]=3; G.n++; }
  lll p=1; for(int i=0;i<G.n;i++) for(int j=0;j<G.ex[i];j++) p*=G.pv[i];
  while(p>1){
    bestDiv=0; dfsDiv(0,1);
    if(!bestDiv) return false;
    out.push_back(bestDiv); p/=bestDiv; divBy(bestDiv);
    if(out.size()>64) return false;
  }
  sort(out.begin(), out.end());
  return true;
}
static bool cmpGreater(const vector<ull>&a, const vector<ull>&b){ // base-b numbers, a>b?
  if(a.size()!=b.size()) return a.size()>b.size();
  for(size_t i=0;i<a.size();i++) if(a[i]!=b[i]) return a[i]>b[i];
  return false;
}
// all divisors of v^3 that are <= lim (sorted ascending)
static void genDiv(ull v, ull lim, vector<ull>& out){
  out.clear(); ull n=v; ull pv[16]; int ex[16]; int nn=0;
  for(ull d=2; d*d<=n; ++d) if(n%d==0){ int c=0; while(n%d==0){n/=d;c++;} pv[nn]=d; ex[nn]=3*c; nn++; }
  if(n>1){ pv[nn]=n; ex[nn]=3; nn++; }
  vector<ull> cur; cur.push_back(1);
  for(int i=0;i<nn;i++){
    vector<ull> nx; ull pw=1;
    for(int j=0;j<=ex[i];j++){ for(size_t t=0;t<cur.size();t++){ if(cur[t]>(ull)lim/pw) continue; nx.push_back(cur[t]*pw);} if(pw>(ull)lim/pv[i]) break; pw*=pv[i]; }
    sort(nx.begin(),nx.end()); cur=nx;
  }
  sort(cur.begin(),cur.end()); out=cur;
}
// optimal (minimal) digit multiset for product v^3 in base b; empty if none <=3 digits
static bool optDigits(ull v, int b, vector<ull>& out){
  ull B=b-1; out.clear();
  vector<ull> D; genDiv(v,B,D); // all divisors <= B
  lll p=(lll)v*v*v;
  if(p<=(lll)B){ out.push_back((ull)p); return true; }
  // length 2: smallest a with p/a <= B
  for(size_t i=0;i<D.size();i++){ if(D[i]<2) continue; lll q=p/D[i]; if(q<=(lll)B && q>=2){ out={D[i],(ull)q}; return true; } }
  // length 3: lexicographically smallest a<=b<=c
  for(size_t i=0;i<D.size();i++){ ull a=D[i]; if(a<2) continue;
    for(size_t j=i;j<D.size();j++){ ull bb=D[j]; if(bb<a) continue;
      if((lll)a*(lll)bb>(lll)p) break;
      ull ab=a*bb; ull pp=(ull)p; if(pp%ab) continue;
      ull r=pp/ab; if(r>=bb && r<=B){ out={a,bb,r}; return true; } } }
  return false;
}
int main(){
  int t; if(scanf("%d",&t)!=1) return 0;
  while(t--){
    long long b; if(scanf("%lld",&b)!=1) return 0;
    bool neg=false;
    for(int i=0;i<10;i++) if((long long)NEGTAB[i]==b) neg=true;
    if(neg){ printf("-1\n"); continue; }
    if(b<=130){
      int bi=-1; for(int i=0;i<TBN;i++) if(TB[i].b==b){ bi=i; break; }
      if(bi>=0){ printf("%d",TB[bi].k); for(int j=0;j<TB[bi].k;j++) printf(" %llu",TB[bi].d[j]); printf("\n"); continue; }
      printf("-1\n"); continue;
    }
    long long x=1; while(x*x<=b) x++;                // (x-1)^2<=b<x^2
    long long y=0; while((y+1)*(y+1)*(y+1)<=b) y++;  // y^3<=b<(y+1)^3
    bool done=false;
    for(long long dx=-3; dx<=3 && !done; dx++) for(long long dy=-3; dy<=3 && !done; dy++){
      long long X=x+dx, Y=y+dy;
      if(X<2||Y<2) continue;
      lll v=(lll)X*Y; if(v<2 || v>b-1) continue;
      lll p=v*v*v; if(p>(lll)PMAX) continue;
      vector<ull> g; if(!greedyDigits((ull)v,b,g)) continue;
      vector<ull> cand((size_t)3,(ull)v);
      vector<ull> opt;
      if(optDigits((ull)v,b,opt) && cmpGreater(g,opt)){ // f(p) > opt  => counterexample
        if(opt.size()<=3){ cand=opt; }
        printf("%d",(int)cand.size());
        for(size_t i=0;i<cand.size();i++) printf(" %llu",cand[i]);
        printf("\n");
        done=true;
      }
    }
    if(!done) printf("-1\n");
  }
  return 0;
}
