#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;scanf("%d",&n);vector<ll> a(n);ll tot=0;
for(int i=0;i<n;i++){scanf("%lld",&a[i]);tot+=a[i];}
ll need=(tot+1)/2;sort(a.rbegin(),a.rend());ll s=0;int cnt=0;
for(int i=0;i<n;i++){s+=a[i];cnt++;if(s>=need)break;}
printf("%d\n",cnt);return 0;}
