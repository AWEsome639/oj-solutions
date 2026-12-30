#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
static int bit[100005];
static void upd(int i,int n){ for(;i<=n;i+=i&-i) bit[i]++; }
static int qry(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
 vector<string> w(n), r(n);
 vector<int> idx(n);
 for(int i=0;i<n;i++){ char buf[32]; scanf("%s",buf); w[i]=buf; r[i]=string(w[i].rbegin(), w[i].rend()); idx[i]=i; }
 vector<int> byW(n); for(int i=0;i<n;i++) byW[i]=i;
 sort(byW.begin(), byW.end(), [&](int a,int b){ return w[a]<w[b]; });
 vector<int> byR(n); for(int i=0;i<n;i++) byR[i]=i;
 sort(byR.begin(), byR.end(), [&](int a,int b){ return r[a]<r[b]; });
 vector<int> rr(n); for(int k=0;k<n;k++) rr[byR[k]]=k+1;
 long long inv=0;
 for(int i=0;i<n;i++){ int v=rr[byW[i]]; inv += (long long)i - qry(v); upd(v,n); }
 printf("%lld\n", inv);
 return 0;}
