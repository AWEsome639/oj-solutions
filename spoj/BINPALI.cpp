#include <bits/stdc++.h>
using namespace std;
int main(){const long long LIM=2147483647LL;vector<int> pals;for(int L=1;L<=31;L++){int h=(L+1)/2;for(int v=1<<(h-1);v<(1<<h);v++){long long x=0;int bits[32];for(int k=h-1;k>=0;k--)bits[k]=(v>>(h-1-k))&1; // wrong direction guard
 (void)bits; break;}break;}
 // simple string based generation
 pals.clear();
 for(int L=1;L<=31;L++){int h=(L+1)/2;for(int v=1<<(h-1);v<(1<<h);v++){string b;for(int k=h-1;k>=0;k--)b+=((v>>k)&1)?'1':'0';string full=b;if(L%2==0){for(int k=0;k<h;k++)full+=b[h-1-k];}else{for(int k=1;k<h;k++)full+=b[h-1-k];}long long x=0;for(char c:full)x=x*2+(c-'0');if(x<=LIM)pals.push_back((int)x);}}
 pals.push_back(0);
 sort(pals.begin(),pals.end());
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve(1<<20);char num[24];while(T--){long long A,B;if(scanf("%lld %lld",&A,&B)!=2)break;if(A>B)swap(A,B);auto lo=lower_bound(pals.begin(),pals.end(),(int)A);auto hi=upper_bound(pals.begin(),pals.end(),(int)B);if(lo==hi){out+="none\n";}else{bool first=true;for(auto it=lo;it!=hi;it++){if(!first)out+=' ';first=false;int l=sprintf(num,"%d",*it);out.append(num,l);}out+='\n';}if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
