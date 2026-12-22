#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>A(N);int mx=0;for(int i=0;i<N;i++){scanf("%d",&A[i]);if(A[i]>mx)mx=A[i];}
 vector<int> cnt(mx+1,0);for(int i=0;i<N;i++)cnt[A[i]]++;
 vector<int> suf(mx,0);int run=0;
 for(int j=mx-1;j>=0;j--){run+=cnt[j+1];suf[j]=run;}
 vector<int> out;long long carry=0;
 for(int j=0;j<mx;j++){long long cur=(long long)suf[j]+carry;out.push_back((int)(cur%10));carry=cur/10;}
 while(carry){out.push_back((int)(carry%10));carry/=10;}
 string s;for(int k=(int)out.size()-1;k>=0;k--)s+=char('0'+out[k]);
 size_t p=0;while(p+1<s.size()&&s[p]=='0')p++;
 puts(s.c_str()+p);return 0;}
