#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct V{ll dx,dy;int idx;};
static ll mygcd(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
static int halfp(ll x,ll y){return (y>0||(y==0&&x>0))?0:1;}
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<V> vs(N);vector<int>posOf(N);
 for(int i=0;i<N;i++){ll x,y;scanf("%lld %lld",&x,&y);ll g=mygcd(llabs(x),llabs(y));if(g==0)g=1;vs[i]={x/g,y/g,i};}
 vector<int> ord(N);for(int i=0;i<N;i++)ord[i]=i;
 sort(ord.begin(),ord.end(),[&](int a,int b){const V&u=vs[a];const V&w=vs[b];int hu=halfp(u.dx,u.dy),hw=halfp(w.dx,w.dy);if(hu!=hw)return hu<hw;return (__int128)u.dx*w.dy-(__int128)u.dy*w.dx>0;});
 int M=0;vector<ll> cnt; // per direction counts
 vector<pair<ll,ll>> dirs;
 for(int k=0;k<N;k++){int id=ord[k];ll dx=vs[id].dx,dy=vs[id].dy;
   if(dirs.empty()||dirs.back().first!=dx||dirs.back().second!=dy){dirs.push_back({dx,dy});cnt.push_back(0);M++;}
   posOf[id]=M-1;cnt[M-1]++;}
 vector<ll> pref(M+1,0);for(int k=0;k<M;k++)pref[k+1]=pref[k]+cnt[k];
 string out;out.reserve((size_t)Q*8);
 for(int qi=0;qi<Q;qi++){int A,B;scanf("%d %d",&A,&B);int pa=posOf[A-1],pb=posOf[B-1];ll ans;
   if(pa==pb)ans=cnt[pa];
   else if(pb<=pa)ans=pref[pa+1]-pref[pb];
   else ans=(pref[M]-pref[pb])+pref[pa+1];
   out+=to_string(ans);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
