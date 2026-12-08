#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n,k;if(scanf("%d %d",&n,&k)!=2)return 0;
std::vector<int> a(n);for(int i=0;i<n;i++)a[i]=i+1;
while(k--){int A,B,C;if(scanf("%d %d %d",&A,&B,&C)!=3)break;
 std::vector<int> cut(a.begin()+(A-1),a.begin()+B);
 a.erase(a.begin()+(A-1),a.begin()+B);
 int pos=C;
 a.insert(a.begin()+pos,cut.begin(),cut.end());}
for(int i=0;i<10&&i<(int)a.size();i++)printf("%d\n",a[i]);return 0;}
