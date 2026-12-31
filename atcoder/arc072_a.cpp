#include <bits/stdc++.h>
using namespace std;
int n;vector<long long>a;
long long calc(int startSign){
 long long s=0,cost=0;int sign=startSign;
 for(int i=0;i<n;i++){s+=a[i];
  if(sign>0){if(s<=0){cost+=1-s;s=1;}}
  else{if(s>=0){cost+=s+1;s=-1;}}
  sign=-sign;}
 return cost;}
int main(){if(scanf("%d",&n)!=1)return 0;a.resize(n);for(auto&x:a)scanf("%lld",&x);
 long long r1=calc(1),r2=calc(-1);printf("%lld\n",min(r1,r2));return 0;}
