#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
char s[200005],t[200005];
int main(){int n;if(scanf("%d %s %s",&n,s,t)!=3)return 0;
vector<int> a,b;int firstA=-1,lastB=-1;
for(int i=0;i<n;i++){if(t[i]=='A'&&firstA<0)firstA=i;if(t[i]=='B')lastB=i;}
for(int i=0;i<n;i++){if(s[i]==t[i])continue;if(t[i]=='A')a.push_back(i);else b.push_back(i);}
long long ca=a.size(),cb=b.size();
if(!a.empty()&&lastB<0){printf("-1\n");return 0;}
if(!b.empty()&&firstA<0){printf("-1\n");return 0;}
for(size_t i=0;i<a.size();i++)if((int)a[i]>=lastB){printf("-1\n");return 0;}
for(size_t i=0;i<b.size();i++)if((int)b[i]<=firstA){printf("-1\n");return 0;}
int p=0;long long m=0;
for(size_t i=0;i<a.size();i++){while(p<(int)b.size()&&b[p]<=a[i])p++;if(p<(int)b.size()){m++;p++;}}
printf("%lld\n",ca+cb-m);return 0;}
