#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=998244353, RT=3;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
void ntt(vector<int>& a,bool inv){
 int n=a.size();
 for(int i=1,j=0;i<n;i++){int bit=n>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j)swap(a[i],a[j]);}
 for(int len=2;len<=n;len<<=1){
  int wl=(int)pw(RT,(MOD-1)/len);if(inv)wl=(int)pw(wl,MOD-2);
  for(int i=0;i<n;i+=len){ll w=1;int half=len>>1;for(int j=0;j<half;j++){int u=a[i+j],v=(int)(a[i+j+half]*w%MOD);int x=u+v;if(x>=MOD)x-=MOD;int y=u-v;if(y<0)y+=MOD;a[i+j]=x;a[i+j+half]=y;w=w*wl%MOD;}}
 }
 if(inv){ll invn=pw(n,MOD-2);for(int i=0;i<n;i++)a[i]=(int)(a[i]*invn%MOD);}
}
vector<int> mul(vector<int>&a,vector<int>&b){
 if(a.empty()||b.empty())return {};
 if(min(a.size(),b.size())<=32){vector<int> c(a.size()+b.size()-1,0);for(size_t i=0;i<a.size();i++)for(size_t j=0;j<b.size();j++)c[i+j]=(c[i+j]+(ll)a[i]*b[j])%MOD;return c;}
 int need=a.size()+b.size()-1;int n=1;while(n<need)n<<=1;
 vector<int> fa(n,0),fb(n,0);copy(a.begin(),a.end(),fa.begin());copy(b.begin(),b.end(),fb.begin());
 ntt(fa,false);ntt(fb,false);for(int i=0;i<n;i++)fa[i]=(ll)fa[i]*fb[i]%MOD;ntt(fa,true);fa.resize(need);return fa;
}
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int> cnt(N+1,0),b(N+1,0);for(int i=0;i<N;i++){int c;scanf("%d",&c);cnt[c]++;}for(int i=0;i<N;i++){int g;scanf("%d",&g);b[g]++;}
 vector<ll> fact(N+1),invf(N+1);fact[0]=1;for(int i=1;i<=N;i++)fact[i]=fact[i-1]*i%MOD;invf[N]=pw(fact[N],MOD-2);for(int i=N;i>=1;i--)invf[i-1]=invf[i]*i%MOD;
 vector<vector<int>> pool;pool.reserve(2*N+5);
 priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
 for(int c=1;c<=N;c++){if(b[c]==0||cnt[c]==0)continue;int m=min(b[c],cnt[c]);vector<int> P(m+1);
   for(int t=0;t<=m;t++){ll v=fact[b[c]]*invf[b[c]-t]%MOD*invf[cnt[c]-t]%MOD*invf[t]%MOD*invf[t]%MOD; // b! cnt! /((b-t)!(cnt-t)! t! t!) *? need C(b,t)C(cnt,t)t! = b!cnt!/(t!(b-t)!(cnt-t)!)
     v=fact[b[c]]*invf[t]%MOD*invf[b[c]-t]%MOD*fact[cnt[c]]%MOD*invf[t]%MOD*invf[cnt[c]-t]%MOD*fact[t]%MOD;
     if(t&1){v=(MOD-v)%MOD;}
     P[t]=(int)v;
   }
   pool.push_back(move(P));pq.push(make_pair((int)pool.back().size(),(int)pool.size()-1));
 }
 if(pq.empty()){printf("1\n");return 0;}
 while(pq.size()>1){auto a=pq.top();pq.pop();auto c=pq.top();pq.pop();vector<int> r=mul(pool[a.second],pool[c.second]);pool.push_back(move(r));pq.push(make_pair((int)pool.back().size(),(int)pool.size()-1));}
 vector<int>& q=pool[pq.top().second];
 ll numer=0;for(size_t s=0;s<q.size();s++){numer=(numer+(ll)q[s]*fact[N-s])%MOD;}
 ll ans=numer*invf[N]%MOD;
 printf("%lld\n",ans);return 0;}
