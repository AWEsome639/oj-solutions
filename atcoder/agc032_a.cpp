#include <cstdio>
#include <vector>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<int> b(n);for(int i=0;i<n;i++)scanf("%d",&b[i]);
vector<int> rec;
for(int step=n;step>=1;step--){int pos=-1;for(int i=(int)b.size()-1;i>=0;i--)if(b[i]==i+1){pos=i;break;}
 if(pos<0){printf("-1\n");return 0;}rec.push_back(b[pos]);b.erase(b.begin()+pos);}
for(int i=(int)rec.size()-1;i>=0;i--)printf("%d\n",rec[i]);
return 0;}
