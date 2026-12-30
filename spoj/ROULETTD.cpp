#include <cstdio>
#include <vector>
using namespace std;
int main(){
  int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
  vector<long long> a(N);
  for(int i=0;i<N;i++) scanf("%lld",&a[i]);
  long long p1=0,p2=0,s1=0,s2=0;
  long long sp1,sp2;
  while(scanf("%lld %lld",&sp1,&sp2)==2){
    p1=(p1+sp1)%N; s1+=a[p1];
    p2=(p2+sp2)%N; s2+=a[p2];
    if(s1-s2>K){ printf("P1\n"); return 0; }
    if(s2-s1>K){ printf("P2\n"); return 0; }
    if(s1==s2){ printf("BAD LUCK\n"); return 0; }
  }
  return 0;
}
