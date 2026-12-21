#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<lll>P0(N+1,0),P1(N+1,0),P2(N+1,0);
 for(int i=1;i<=N;i++){long long a;scanf("%lld",&a);P0[i]=P0[i-1]+a;P1[i]=P1[i-1]+(lll)a*i;P2[i]=P2[i-1]+(lll)a*i*i;}
 string out;
 while(Q--){int L,R;scanf("%d %d",&L,&R);lll s0=P0[R]-P0[L-1],s1=P1[R]-P1[L-1],s2=P2[R]-P2[L-1];lll ans=-s2+(lll)(R+L)*s1-(lll)(L-1)*(R+1)*s0;
   if(ans==0)out+="0\n";else{string s;lll v=ans;bool neg=false;if(v<0){neg=true;v=-v;}while(v>0){s.push_back((char)('0'+(int)(v%10)));v/=10;}if(neg)s.push_back('-');reverse(s.begin(),s.end());out+=s;out+='\n';}}
 fputs(out.c_str(),stdout);return 0;}
