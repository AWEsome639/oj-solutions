#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<int>a(n),b(n);for(int i=0;i<n;i++)scanf("%d",&a[i]);for(int i=0;i<n;i++)scanf("%d",&b[i]);vector<int>x=a,y=b;sort(x.begin(),x.end());sort(y.begin(),y.end());if(x!=y){printf("No\n");return 0;}
bool dup=false;for(int i=1;i<n;i++)if(x[i]==x[i-1])dup=true;
if(dup){printf("Yes\n");return 0;}
map<int,int>pos;for(int i=0;i<n;i++)pos[a[i]]=i;
vector<int>p(n);for(int i=0;i<n;i++)p[i]=pos[b[i]];
long long inv=0;vector<int>bit(n+1,0);
for(int i=n-1;i>=0;i--){for(int j=p[i];j>0;j-=j&-j)inv+=bit[j];for(int j=p[i]+1;j<=n;j+=j&-j)bit[j]++;}
printf("%s\n",inv%2==0?"Yes":"No");return 0;}
