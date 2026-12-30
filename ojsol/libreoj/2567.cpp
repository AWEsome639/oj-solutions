#include <bits/stdc++.h>
using namespace std;
const int P = 1000000007;
const int MAXN = 505;
const int MAXT = MAXN * 2;
int a[MAXN], b[MAXN];
long long f[MAXT][MAXN], sumj[MAXT], lim[MAXT], inv[MAXT];
int main(){
    int N;
    scanf("%d", &N);
    vector<long long> t;
    vector<pair<long long,long long>> ab(N+1);
    for (int i=1;i<=N;i++){
        scanf("%lld %lld", &ab[i].first, &ab[i].second);
        t.push_back(ab[i].first);
        t.push_back(ab[i].second+1);
    }
    sort(t.begin(), t.end());
    t.erase(unique(t.begin(), t.end()), t.end());
    int cnt = (int)t.size();
    auto lb = [&](long long x){ return (int)(lower_bound(t.begin(),t.end(),x)-t.begin())+1; };
    for (int i=1;i<=N;i++){
        a[i]=lb(ab[i].first);
        b[i]=lb(ab[i].second+1);
    }
    inv[1]=1;
    for (int i=2;i<MAXT;i++) inv[i]=inv[P%i]*(P-P/i)%P;
    for (int j=0;j<MAXT;j++) sumj[j]=1;
    for (int i=1;i<=N;i++){
        for (int j=a[i];j<b[i];j++){
            long long ln=t[j]-t[j-1];
            lim[j]++;
            for (int k=(int)lim[j]-1;k>=1;k--)
                f[j][k+1]=(f[j][k+1]+f[j][k]*(ln-k)%P*inv[k+1])%P;
            f[j][1]=(f[j][1]+sumj[j-1]*ln)%P;
        }
        for (int j=1;j<cnt;j++){
            sumj[j]=sumj[j-1];
            for (int k=0;k<=lim[j];k++) sumj[j]=(sumj[j]+f[j][k])%P;
        }
    }
    printf("%lld\n", (sumj[cnt-1]-1+P)%P);
    return 0;
}
