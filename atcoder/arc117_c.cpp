#include <bits/stdc++.h>
using namespace std;

// Lucas: C(n,k) mod 3
int comb3mod(int n, int k){
    static int tab[3][3] = {{1,0,0},{1,1,0},{1,2,1}};
    int res = 1;
    while(n > 0 || k > 0){
        int nd = n % 3, kd = k % 3;
        if(kd > nd) return 0;
        res = res * tab[nd][kd] % 3;
        n /= 3; k /= 3;
    }
    return res;
}

int main(){
    int N;
    string s;
    char buf[400005];
    if(scanf("%d %s", &N, buf)!=2) return 0;
    s = buf;
    long long sum = 0;
    for(int i = 0; i < N; i++){
        int v = (s[i] == 'B' ? 0 : (s[i] == 'W' ? 1 : 2));
        int c = comb3mod(N - 1, i);
        sum = (sum + (long long)v * c) % 3;
    }
    if((N - 1) % 2 == 1) sum = (3 - sum) % 3;
    printf("%c\n", "BWR"[sum]);
    return 0;
}
