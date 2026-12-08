#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> a(n);
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; }
    // 先去重相邻相同高度，再数严格局部极小
    vector<int> b;
    for(int i=0;i<n;i++) if(b.empty()||b.back()!=a[i]) b.push_back(a[i]);
    int cnt=0;
    for(size_t i=1;i+1<b.size();i++) if(b[i]<b[i-1]&&b[i]<b[i+1]) cnt++;
    printf("%d\n", cnt);
    return 0;
}
