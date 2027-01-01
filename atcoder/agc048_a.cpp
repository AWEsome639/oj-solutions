#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string T0="atcoder";while(T--){char b[1005];scanf("%s",b);string s=b;int n=s.size();bool gt=false;for(int i=0;i<min(n,(int)T0.size());i++){if(s[i]!=T0[i]){gt=s[i]>T0[i];break;}}if(n>(int)T0.size()&&s.compare(0,7,T0)==0)gt=true;
long long ans=-1;
for(int j=0;j<=min(6,n-1);j++){
  if(s.compare(0,j,T0,0,j)!=0)break;
  for(int k=j+1;k<n;k++){
    bool ok = s[k]>T0[j];
    if(!ok && j==6 && n>=8 && s[k]==T0[6]) ok=true;
    if(ok){long long c=k-j; if(ans<0||c<ans)ans=c; break;}
  }
}
if(gt)ans=0;
printf("%lld\n",ans);}return 0;}
