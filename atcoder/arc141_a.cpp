#include <cstdio>
#include <string>
#include <cstring>
using namespace std;
char buf[500005];
char best[500005];int bestLen=0;
bool bigger(const char*a,int la,const char*b,int lb){if(la!=lb)return la>lb;return strcmp(a,b)>0;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){
 if(scanf("%s",buf)!=1)return 0;int n=strlen(buf);bestLen=0;
 for(int L=1;2*L<=n;L++){ if(n%L)continue;
   char rep[500005];for(int i=0;i<n;i++)rep[i]=buf[i%L];rep[n]=0;
   char cand[500005];int ok=0;
   if(strncmp(rep,buf,n)<=0){memcpy(cand,rep,n+1);ok=1;}
   else { for(int i=0;i<L;i++)cand[i]=buf[i];cand[L]=0;
     int j=L-1;while(j>=0&&cand[j]=='0'){cand[j]='9';j--;}
     if(j>=0){cand[j]--; if(cand[0]!='0'){char r2[500005];for(int i=0;i<n;i++)r2[i]=cand[i%L];r2[n]=0;if(!ok){memcpy(cand,r2,n+1);ok=1;}else if(bigger(r2,n,cand,n))memcpy(cand,r2,n+1);} }
     else ok=ok;
   }
   if(ok&&bigger(cand,n,best,bestLen)){memcpy(best,cand,n+1);bestLen=n;}
 }
 if(n-1>=1){char nn[500005];for(int i=0;i<n-1;i++)nn[i]='9';nn[n-1]=0;if(bigger(nn,n-1,best,bestLen)){memcpy(best,nn,n);bestLen=n-1;}}
 if(bestLen==0)printf("-1\n");else printf("%s\n",best);
}
return 0;}
