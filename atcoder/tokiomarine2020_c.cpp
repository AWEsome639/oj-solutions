#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K;
    if (scanf("%d %lld", &N, &K) != 2) return 0;
    vector<int> a(N + 1), b(N + 1), dif(N + 2);
    for (int i = 1; i <= N; i++) scanf("%d", &a[i]);
    for (long long t = 0; t < K; t++){
        bool stable = 1;
        for (int i = 1; i <= N; i++) if (a[i] != N){ stable = 0; break; }
        if (stable) break;
        fill(dif.begin(), dif.end(), 0);
        for (int i = 1; i <= N; i++){
            int l = i - a[i] < 1 ? 1 : i - a[i];
            int r = i + a[i] > N ? N : i + a[i];
            dif[l]++; if (r + 1 <= N) dif[r + 1]--;
        }
        int cur = 0;
        for (int i = 1; i <= N; i++){ cur += dif[i]; b[i] = cur; }
        a = b;
    }
    for (int i = 1; i <= N; i++) printf("%d%c", a[i], i == N ? '\n' : ' ');
    return 0;
}
