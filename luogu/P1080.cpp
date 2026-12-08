#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstring>
typedef long long ll;
struct M{std::vector<int> d;};
static M from(ll x){M r;while(x){r.d.push_back((int)(x%1000000000));x/=1000000000;}if(r.d.empty())r.d.push_back(0);return r;}
static M mul(const M&a,ll b){M r;r.d.assign(a.d.size(),0);ll carry=0;
 for(size_t i=0;i<a.d.size();i++){ll cur=(ll)a.d[i]*b+carry;r.d[i]=(int)(cur%1000000000);carry=cur/1000000000;}
 while(carry){r.d.push_back((int)(carry%1000000000));carry/=1000000000;}
 while(r.d.size()>1&&r.d.back()==0)r.d.pop_back();return r;}
static M divmod(const M&a,ll b){M r;r.d.assign(a.d.size(),0);ll rem=0;
 for(int i=(int)a.d.size()-1;i>=0;i--){ll cur=rem*1000000000+a.d[i];r.d[i]=(int)(cur/b);rem=cur%b;}
 while(r.d.size()>1&&r.d.back()==0)r.d.pop_back();return r;}
static bool cmpM(const M&a,const M&b){if(a.d.size()!=b.d.size())return a.d.size()<b.d.size();
 for(int i=(int)a.d.size()-1;i>=0;i--)if(a.d[i]!=b.d[i])return a.d[i]<b.d[i];return false;}
static void out(const M&a){printf("%d",a.d.back());for(int i=(int)a.d.size()-2;i>=0;i--)printf("%09d",a.d[i]);printf("\n");}
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<std::pair<ll,ll>> v(n+1);for(int i=0;i<=n;i++)scanf("%lld %lld",&v[i].first,&v[i].second);
std::vector<int> ord;for(int i=1;i<=n;i++)ord.push_back(i);
std::sort(ord.begin(),ord.end(),[&](int x,int y){return v[x].first*v[x].second<v[y].first*v[y].second;});
M prod=from(v[0].first),best=from(0);
for(int t=0;t<n;t++){int i=ord[t];M cur=divmod(prod,v[i].second);if(cmpM(best,cur))best=cur;prod=mul(prod,v[i].first);}
out(best);return 0;}
