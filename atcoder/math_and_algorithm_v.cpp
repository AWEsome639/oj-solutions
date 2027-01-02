#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<long long>a(n);for(auto&v:a)scanf("%lld",&v);
sort(a.begin(),a.end());long long ans=0;int i=0,j=n-1;
while(i<j){long long s=a[i]+a[j];
 if(s==100000){long long li=i,ri=j;
  while(li<j&&a[li]==a[i])li++;
  while(ri>i&&a[ri]==a[j])ri--;
  if(a[i]==a[j]){long long m=j-i+1;ans+=m*(m-1)/2;i=j+1;}
  else{ans+=(li-i)*(j-ri);i=li;j=ri;}
 } else if(s<100000)i++;else j--;}
printf("%lld\n",ans);}
