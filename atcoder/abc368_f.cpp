#include <cstdio>
#include <vector>
using namespace std;
int main(){
    const int MX=100000;
    vector<int> spf(MX+1,0), omega(MX+1,0);
    for(int i=2;i<=MX;i++){
        if(spf[i]==0){ for(long long j=i;j<=MX;j+=i) if(spf[j]==0) spf[j]=i; }
    }
    for(int i=2;i<=MX;i++){ omega[i]=omega[i/spf[i]]+1; }
    int n; scanf("%d",&n);
    int x=0;
    for(int i=0;i<n;i++){ int a; scanf("%d",&a); x^=omega[a]; }
    printf("%s\n", x? "Anna":"Bruno");
    return 0;
}
