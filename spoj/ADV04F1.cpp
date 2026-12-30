#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
static const int N=70;
static unsigned char dist_[71*71*71*71];
static inline int pack4(int a,int b,int c,int d){ return ((a*71+b)*71+c)*71+d; }
int main(){
  memset(dist_, 255, sizeof(dist_));
  vector<int> q; q.reserve(1000000);
  int st=pack4(1,2,3,4);
  dist_[st]=0; q.push_back(st);
  size_t head=0;
  while(head<q.size()){
    int s=q[head++];
    int p[4]; int t=s;
    p[3]=t%71; t/=71; p[2]=t%71; t/=71; p[1]=t%71; p[0]=t/71;
    unsigned char nd=(unsigned char)(dist_[s]+1);
    for(int i=0;i<4;i++){
      // shift by +-1
      for(int dx=-1; dx<=1; dx+=2){
        int np=p[i]+dx;
        if(np<1||np>N) continue;
        bool occ=false;
        for(int j=0;j<4;j++) if(j!=i && p[j]==np) occ=true;
        if(occ) continue;
        int a[4]; for(int j=0;j<4;j++) a[j]=p[j];
        a[i]=np;
        for(int x=0;x<4;x++) for(int y=x+1;y<4;y++) if(a[x]>a[y]){int tmp=a[x];a[x]=a[y];a[y]=tmp;}
        int ns=pack4(a[0],a[1],a[2],a[3]);
        if(dist_[ns]==255){ dist_[ns]=nd; q.push_back(ns); }
      }
      // mirror about each other chip
      for(int j=0;j<4;j++){
        if(j==i) continue;
        int np=2*p[j]-p[i];
        if(np<1||np>N) continue;
        bool occ=false;
        for(int k2=0;k2<4;k2++) if(k2!=i && p[k2]==np) occ=true;
        if(occ) continue;
        int a[4]; for(int k2=0;k2<4;k2++) a[k2]=p[k2];
        a[i]=np;
        for(int x=0;x<4;x++) for(int y=x+1;y<4;y++) if(a[x]>a[y]){int tmp=a[x];a[x]=a[y];a[y]=tmp;}
        int ns=pack4(a[0],a[1],a[2],a[3]);
        if(dist_[ns]==255){ dist_[ns]=nd; q.push_back(ns); }
      }
    }
  }
  fprintf(stderr,"reachable=%zu\n", q.size());
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int a,b,c,d; scanf("%d %d %d %d",&a,&b,&c,&d);
    int st2=pack4(a,b,c,d);
    printf("%d\n", dist_[st2]==255? -1 : (int)dist_[st2]);
  }
  return 0;
}
