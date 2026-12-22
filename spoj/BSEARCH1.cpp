#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readint(long long &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);int sign=1;if(c=='-'){sign=-1;c=gc();}long long v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v*sign;return true;}
int main(){long long N,Q;if(!readint(N))return 0;readint(Q);vector<long long> a(N);for(long long i=0;i<N;i++)readint(a[i]);string out;out.reserve((size_t)Q*8);char buf[24];for(long long q=0;q<Q;q++){long long x;readint(x);auto it=lower_bound(a.begin(),a.end(),x);long long ans=-1;if(it!=a.end()&&*it==x)ans=it-a.begin();int l=sprintf(buf,"%lld\n",ans);out.append(buf,l);if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
