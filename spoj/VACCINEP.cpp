#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readll(ll &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);ll v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v;return true;}
int main(){ll n,k;if(!readll(n))return 0;readll(k);vector<ll> xs(n),ys(n);for(ll i=0;i<n;i++){readll(xs[i]);readll(ys[i]);}
 unordered_map<ll,vector<ll>> cols;cols.reserve(k*2+10);
 for(ll i=0;i<k;i++){ll t;readll(t);t--;cols[xs[t]].push_back(ys[t]);}
 for(auto &kv:cols) sort(kv.second.begin(),kv.second.end());
 vector<int> pri(n);vector<pair<int,int>> ord;ord.reserve(n);
 for(int i=0;i<n;i++){ll x=xs[i],y=ys[i];int cnt=0;for(ll xx=x-10;xx<=x+10;xx++){auto it=cols.find(xx);if(it==cols.end())continue;auto &v=it->second;cnt+=(int)(upper_bound(v.begin(),v.end(),y+10)-lower_bound(v.begin(),v.end(),y-10));}pri[i]=cnt;ord.push_back({-cnt,i});}
 sort(ord.begin(),ord.end());
 string out;out.reserve(n*8);char buf[16];for(int i=0;i<n;i++){int l=sprintf(buf,"%d%c",ord[i].second+1,i+1<n?' ':'\n');out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
