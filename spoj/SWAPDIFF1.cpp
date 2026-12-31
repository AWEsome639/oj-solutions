#include <cstdio>
#include <cstdlib>
#include <vector>
static char *_b;static size_t _l,_p;
static void init(){size_t cap=1<<20,sz=0;_b=(char*)malloc(cap);
 while(1){if(sz+4096>cap){cap*=2;_b=(char*)realloc(_b,cap);}
  size_t r=fread(_b+sz,1,4096,stdin);if(!r)break;sz+=r;}_l=sz;_p=0;}
static bool tok(long long &v){while(_p<_l&&(_b[_p]<'0'||_b[_p]>'9')&&_b[_p]!='-')_p++;
 if(_p>=_l)return false;int sg=1;if(_b[_p]=='-'){sg=-1;_p++;}
 long long x=0;while(_p<_l&&_b[_p]>='0'&&_b[_p]<='9'){x=x*10+(_b[_p]-'0');_p++;}v=sg*x;return true;}
int main(){
 init();
 long long T;if(!tok(T))return 0;
 std::vector<int> bit;
 for(long long tc=0;tc<T;tc++){
  long long N;if(!tok(N))break;
  bit.assign((size_t)N+2,0);
  long long inv=0;
  for(long long i=0;i<N;i++){
   long long x;if(!tok(x))break;
   // count already inserted greater than x
   long long greater=0;
   for(long long k=x+1;k<=N;k+=(k&(-k)))greater+=bit[(size_t)k];
   inv+=greater;
   for(long long k=x;k>0;k-=(k&(-k)))bit[(size_t)k]+=1;
  }
  printf("%lld\n",inv);
 }
 return 0;
}
