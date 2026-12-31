#include <cstdio>
#include <cstdlib>
static char *_b;static size_t _l,_p;
static void init(){size_t cap=1<<20,sz=0;_b=(char*)malloc(cap);
 while(1){if(sz+4096>cap){cap*=2;_b=(char*)realloc(_b,cap);}
  size_t r=fread(_b+sz,1,4096,stdin);if(!r)break;sz+=r;}_l=sz;_p=0;}
static bool tok(long long &v){while(_p<_l&&(_b[_p]<'0'||_b[_p]>'9')&&_b[_p]!='-')_p++;
 if(_p>=_l)return false;int sg=1;if(_b[_p]=='-'){sg=-1;_p++;}
 long long x=0;while(_p<_l&&_b[_p]>='0'&&_b[_p]<='9'){x=x*10+(_b[_p]-'0');_p++;}v=sg*x;return true;}
int main(){
 init();
 long long N;if(!tok(N))return 0;
 const int LIM=1000001;
 static int last[1000002];
 for(int i=0;i<LIM;i++)last[i]=-1;
 long long best=-1;
 for(long long i=0;i<N;i++){
  long long a;if(!tok(a))break;
  int v=(int)a;
  if(last[v]>=0){long long len=i-last[v]+1;if(best<0||len<best)best=len;}
  last[v]=(int)i;
 }
 if(best<0)printf("-420\n");else printf("%lld\n",best);
 return 0;
}
