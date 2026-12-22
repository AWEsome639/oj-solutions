#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=998244353;
const int MAXA=10000000;
vector<int> spf;
vector<signed char> e1,e2;
vector<int> cnt1;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){
 // sieve spf
 spf.assign(MAXA+1,0);
 for(int i=2;i<=MAXA;i++){
   if(!spf[i]){
     spf[i]=i;
     if((ll)i*i<=MAXA)for(ll j=(ll)i*i;j<=MAXA;j+=i)if(!spf[(int)j])spf[(int)j]=i;
   }
 }
 e1.assign(MAXA+1,0);e2.assign(MAXA+1,0);cnt1.assign(MAXA+1,0);
 int T;if(scanf("%d",&T)!=1)return 0;
 vector<int> touched;touched.reserve(100000);
 vector<pair<int,int>> fac;fac.reserve(64);
 string out;out.reserve(1<<20);
 while(T--){
   int N;scanf("%d",&N);vector<int>A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);
   vector<vector<pair<int,int>>> F(N);
   for(int i=0;i<N;i++){
     int x=A[i];
     while(x>1){
       int p=spf[x];int e=0;while(x%p==0){x/=p;e++;}
       F[i].push_back({p,e});
       if(e1[p]==0&&e2[p]==0&&cnt1[p]==0)touched.push_back(p);
       if(e>(int)e1[p]){e2[p]=e1[p];e1[p]=(signed char)e;cnt1[p]=1;}
       else if(e==(int)e1[p]){cnt1[p]++;}
       else if(e>(int)e2[p]){e2[p]=(signed char)e;}
     }
   }
   ll P=1;
   for(size_t k=0;k<touched.size();k++){int p=touched[k];if(e1[p])P=P*pw(p,(int)e1[p])%MOD;}
   for(int i=0;i<N;i++){
     ll ans=P;
     for(size_t j=0;j<F[i].size();j++){
       int p=F[i][j].first,e=F[i][j].second;
       if(e==(int)e1[p]&&cnt1[p]==1){
         int d=(int)e1[p]-(int)e2[p];
         ll invp=pw(p,MOD-2);
         ans=ans*pw(invp,d)%MOD;
       }
     }
     out+=to_string(ans);out+= (i+1==N?'\n':' ');
   }
   for(size_t k=0;k<touched.size();k++){int p=touched[k];e1[p]=0;e2[p]=0;cnt1[p]=0;}
   touched.clear();
 }
 fputs(out.c_str(),stdout);return 0;}
