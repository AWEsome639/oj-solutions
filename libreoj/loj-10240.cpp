#include <bits/stdc++.h>
using namespace std;
typedef vector<int> Big; const int BASE=1000000000;
void mulSmall(Big&a,int m){long long carry=0;for(size_t i=0;i<a.size();i++){long long cur=(long long)a[i]*m+carry;a[i]=(int)(cur%BASE);carry=cur/BASE;}while(carry){a.push_back((int)(carry%BASE));carry/=BASE;}}
void divSmall(Big&a,int d){long long rem=0;for(int i=(int)a.size()-1;i>=0;i--){long long cur=rem*BASE+a[i];a[i]=(int)(cur/d);rem=cur%d;}}
int main(){int N;if(scanf("%d",&N)!=1)return 0;Big c;c.push_back(1);
 for(int k=1;k<=N;k++){mulSmall(c,4*k-2);divSmall(c,k+1);}
 string out;out+=to_string(c.back());for(int i=(int)c.size()-2;i>=0;i--){string s=to_string(c[i]);out+=string(9-s.size(),'0')+s;}
 puts(out.c_str());return 0;}
