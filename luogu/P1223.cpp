#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<pair<ll,int>> a(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i].first)!=1) return 0; a[i].second=i+1; }
    sort(a.begin(), a.end());   // 按接水时间升序，时间相同保持原序（stable 效果）
    ll sum=0, total=0;
    for(int i=0;i<n;i++){
        // 第 i 个（0-based）人的等待时间为前面所有人的接水时间之和
        total += sum;
        sum += a[i].first;
        printf("%d%c", a[i].second, i+1==n?'\n':' ');
    }
    printf("%.2f\n", (double)total/n);
    return 0;
}
