#include <cstdio>
#include <vector>
#include <set>
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::vector<long long> a(N);long long S=0;std::set<long long> st;
for(int i=0;i<N;i++){scanf("%lld",&a[i]);S^=a[i];st.insert(a[i]);}
if(st.count(S)){printf("Win\n");return 0;}
printf(N%2==1?"Win\n":"Lose\n");return 0;}