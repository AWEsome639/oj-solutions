#include <cstdio>
#include <string>
#include <iostream>
#include <vector>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;int n=s.size();bool ok=false;if(n==1){if((s[0]-'0')%8==0)ok=true;}else if(n==2){int a=(s[0]-'0')*10+(s[1]-'0');int b=(s[1]-'0')*10+(s[0]-'0');if(a%8==0||b%8==0)ok=true;}else{vector<int> c(10,0);for(char ch:s)c[ch-'0']++;for(int m=0;m<1000;m+=8){int x=m;int need[10]={0,0,0,0,0,0,0,0,0,0};need[x%10]++;x/=10;need[x%10]++;x/=10;need[x%10]++;bool good=true;for(int d=0;d<10;d++)if(need[d]>c[d]){good=false;break;}if(good){ok=true;break;}}}printf(ok?"Yes\n":"No\n");return 0;}
