#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;std::vector<int>R(n+1),C(n+1);
 for(int i=1;i<=n;i++)scanf("%d",&R[i]);for(int i=1;i<=n;i++)scanf("%d",&C[i]);
 int q;scanf("%d",&q);std::vector<char> out;out.reserve(q);
 for(int i=0;i<q;i++){int r,c;scanf("%d %d",&r,&c);out.push_back((R[r]+C[c]>n)?'#':'.');}
 out.push_back(0);printf("%s\n",&out[0]);return 0;}
