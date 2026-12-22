#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll LIMIT=4000000000000000000LL;
int main(){string X,Y;if(!(cin>>X))return 0;cin>>Y;int nx=X.size(),ny=Y.size();
 vector<ll> len;len.push_back(0);len.push_back(nx);len.push_back(ny);
 while(len.back()<1000000000000000000LL){int k=len.size()-1;__int128 s=(__int128)len[k]+len[k-1];len.push_back((ll)(s>LIMIT?LIMIT:s));}
 int K=len.size()-1;
 vector<array<ll,26>> cnt(K+1);for(int i=0;i<26;i++){cnt[1][i]=cnt[2][i]=0;}
 for(char ch:X)cnt[1][ch-'a']++;for(char ch:Y)cnt[2][ch-'a']++;
 for(int k=3;k<=K;k++)for(int c=0;c<26;c++){__int128 s=(__int128)cnt[k-1][c]+cnt[k-2][c];cnt[k][c]=(ll)(s>LIMIT?LIMIT:s);}
 vector<array<int,26>> px(nx+1),py(ny+1);for(int i=0;i<26;i++){px[0][i]=py[0][i]=0;}
 for(int i=1;i<=nx;i++){px[i]=px[i-1];px[i][X[i-1]-'a']++;}
 for(int i=1;i<=ny;i++){py[i]=py[i-1];py[i][Y[i-1]-'a']++;}
 int Q;scanf("%d",&Q);string out;out.reserve((size_t)Q*12);
 while(Q--){ll L,R;char C;cin>>L>>R>>C;int c=C-'a';
   auto f=[&](ll p)->ll{ if(p<=0)return 0; ll res=0;int k=K; while(k>2){ if(p<=len[k-1])k=k-1; else {res+=cnt[k-1][c];p-=len[k-1];k-=2;} } if(k==1)res+=px[p][c]; else res+=py[p][c]; return res;};
   out+=to_string(f(R)-f(L-1));out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
