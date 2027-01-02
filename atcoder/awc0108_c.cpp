#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, K; cin >> N >> K;
    vector<long long> F(N+1, 0), pre(N+1, 0);
    for (int i=1;i<=N;i++){ cin >> F[i]; pre[i] = pre[i-1] + F[i]; }
    vector<long long> pmax(N+2, LLONG_MIN/4), smax(N+2, LLONG_MIN/4);
    for (int i=1;i<=N;i++) pmax[i] = max(pmax[i-1], F[i]);
    for (int i=N;i>=1;i--) smax[i] = max(smax[i+1], F[i]);
    // 用分数比较：候选值 = max(mo, sum/K)
    long long bestNum = 0, bestDen = 1; bool has = false;
    for (int l=1; l+K-1<=N; l++){
        int r = l+K-1;
        bool hasMo = false; long long mo = 0;
        if (l-1 >= 1){ mo = pmax[l-1]; hasMo = true; }
        if (r+1 <= N){ if (!hasMo || smax[r+1] > mo){ mo = smax[r+1]; hasMo = true; } }
        long long sum = pre[r] - pre[l-1];
        // 候选值 = max(mo/1, sum/K)，窗口覆盖全体时只有 sum/K
        if (!hasMo){
            long long num = sum, den = K;
            if (!has || (__int128)num * bestDen < (__int128)bestNum * den){ bestNum = num; bestDen = den; has = true; }
            continue;
        }
        if (mo * (long long)K >= sum){
            // 值为 mo
            long long num = mo, den = 1;
            if (!has || (__int128)num * bestDen < (__int128)bestNum * den){ bestNum = num; bestDen = den; has = true; }
            // 注意 den=1 与 bestDen 交叉相乘
        } else {
            long long num = sum, den = K;
            if (!has || (__int128)num * bestDen < (__int128)bestNum * den){ bestNum = num; bestDen = den; has = true; }
        }
    }
    long double val = (long double)bestNum / (long double)bestDen;
    cout.setf(ios::fixed); cout << setprecision(10) << (double)val << "\n";
    return 0;
}
