#include <cstdio>
int main(){
  int N,V; scanf("%d %d",&N,&V);
  long long W[105];
  for(int i=0;i<N;i++) scanf("%lld",&W[i]);
  long long best=-1;
  for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)for(int k=j+1;k<N;k++){
    long long price=(i+1)+(j+1)+(k+1);
    if(price<=V){ long long s=W[i]+W[j]+W[k]; if(s>best)best=s; }
  }
  printf("%lld\n",best);
  return 0;
}
