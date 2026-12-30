#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
 int N; scanf("%d",&N);
 std::vector<long long> a(N);
 for(int i=0;i<N;i++) scanf("%lld",&a[i]);
 if(N==1){ printf("Yes\n"); return 0; }
 std::sort(a.begin(),a.end());
 int h=(N+1)/2;
 for(int j=0;j<(N-1)/2;j++) if(!(a[h+j]>a[j+1])){ printf("No\n"); return 0; }
 printf("Yes\n");
 return 0;
}
