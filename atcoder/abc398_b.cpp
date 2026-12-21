#include <bits/stdc++.h>
using namespace std;
int main(){int cnt[14]={0};for(int i=0;i<7;i++){int x;cin>>x;cnt[x]++;}bool ok=false;for(int a=1;a<=13;a++)if(cnt[a]>=3)for(int b=1;b<=13;b++)if(b!=a&&cnt[b]>=2)ok=true;cout<<(ok?"Yes":"No")<<"\n";return 0;}
