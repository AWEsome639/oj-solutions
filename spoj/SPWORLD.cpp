#include <cstdio>
#include <set>
#include <vector>
using namespace std;
static int gcdi(int a,int b){ while(b){int t=a%b;a=b;b=t;} return a<0?-a:a; }
int main(){
  int MAXN=1002;
  vector<int> g(MAXN+1,0);
  for(int n=3;n<=MAXN;n++){
    set<int> s;
    for(int a=3;a<=(n+2)/2;a++){
      int b=n+2-a;
      if(b<3) continue;
      if(gcdi(a,b)!=1) continue;
      s.insert(g[a]^g[b]);
    }
    int m=0; while(s.count(m)) m++;
    g[n]=m;
  }
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T-->0){
    int N; scanf("%d",&N);
    int x=0;
    for(int i=0;i<N;i++){int s; scanf("%d",&s); x^=g[s];}
    printf("%s\n", x? "Aang":"Korra");
  }
  return 0;
}
