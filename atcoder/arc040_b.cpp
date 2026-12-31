#include <cstdio>
int main(){int N,R;char s[105];if(scanf("%d %d",&N,&R)!=2)return 0;if(scanf("%s",s)!=1)return 0;
int best=1000000;
for(int L=0;L<N;L++){
  int cov=-1,k=0,prev=-1;bool ok=true;
  for(int i=0;i<N;i++){
    if(s[i]!='.')continue;
    if(i<=cov)continue;
    int lo=i-R+1;if(lo<0)lo=0;
    int hi=i;if(hi>L)hi=L;
    int st=hi;
    if(st<lo){ok=false;break;}
    if(st<=prev){ok=false;break;}
    prev=st;k++;
    int r=st+R-1;if(r>N-1)r=N-1;if(r>cov)cov=r;
  }
  if(ok){int c=L+k;if(c<best)best=c;}
}
printf("%d\n",best);return 0;}