#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;int n=s.size();vector<int> pref(n+1,0);for(int i=0;i<n;i++)pref[i+1]=pref[i]+(s[i]=='t');double best=0;
 for(int l=0;l<n;l++)if(s[l]=='t')for(int r=l+2;r<n;r++)if(s[r]=='t'){int cnt=pref[r+1]-pref[l];double v=(double)(cnt-2)/(r-l-1);if(v>best)best=v;}
 printf("%.15f\n",best);return 0;}
