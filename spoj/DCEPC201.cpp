#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);int T;if(!(cin>>T))return 0;while(T--){string s;cin>>s;int n=s.size();int best=-1;for(int p0=0;p0<=1;p0++){vector<int> p(n+1,0);p[0]=p0;for(int j=0;j<n-1;j++){int left=j>=1?p[j-1]:0;p[j+1]=(s[j]-'0')^left^p[j];}int left=n>=2?p[n-2]:0;if((left^p[n-1])==(s[n-1]-'0')){int cnt=0;for(int i=0;i<n;i++)cnt+=p[i];if(best<0||cnt<best)best=cnt;}}printf("%d\n",best);}return 0;}
