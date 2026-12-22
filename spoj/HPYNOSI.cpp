#include <bits/stdc++.h>
using namespace std;
static int res[1000];
static int sqsum(unsigned int x){int s=0;while(x){int dd=x%10;s+=dd*dd;x/=10;}return s;}
int main(){for(int i=0;i<1000;i++)res[i]=-2;res[1]=0;
 for(int s=2;s<1000;s++){if(res[s]!=-2)continue;static int path[2000];int k=0;int x=s;while(res[x]==-2&&k<2000){bool in=false;for(int j=0;j<k;j++)if(path[j]==x){in=true;break;}if(in){for(int j=0;j<k;j++)res[path[j]]=-1;k=-1;break;}path[k++]=x;x=sqsum(x);}if(k==-1)continue;int base=(res[x]==-1)?-1:res[x];if(base==-1){for(int j=0;j<k;j++)res[path[j]]=-1;}else{for(int j=k-1;j>=0;j--){base++;res[path[j]]=base;}}}
 static char ibuf[1<<20];static size_t ip=0,il=0;auto gc=[&]()->int{if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];};
 auto readu=[&](unsigned int &out)->bool{int c;do{c=gc();if(c==-1)return false;}while(c<=32);unsigned long long v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=(unsigned int)v;return true;};
 unsigned int T;if(!readu(T))return 0;string out;out.reserve((size_t)T*5);char buf[16];for(unsigned int i=0;i<T;i++){unsigned int n;if(!readu(n))break;int steps=0;unsigned int x=n;while(x>=1000){x=sqsum(x);steps++;}int r=res[x];int ans=(r<0)?-1:steps+r;int l=sprintf(buf,"%d\n",ans);out.append(buf,l);if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
