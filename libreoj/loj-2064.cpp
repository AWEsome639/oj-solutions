// LOJ 2064 「HAOI2016」找相同字符
// 后缀数组 + 单调栈 O(n1+n2)
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXN = 400005;
int n;
int sa[MAXN], rk[MAXN], tmp[MAXN], cnt[MAXN];
int height_[MAXN];

void buildSA(const unsigned char *s, int N) {
    // s[N-1] 视为最小; 这里使用计数排序倍增, 字符已 <= 200
    int m = 256;
    int *x = rk, *y = tmp;
    for (int i = 0; i < m; i++) cnt[i] = 0;
    for (int i = 0; i < N; i++) cnt[x[i] = s[i]]++;
    for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
    for (int i = N - 1; i >= 0; i--) sa[--cnt[x[i]]] = i;
    for (int k = 1; k < N; k <<= 1) {
        int p = 0;
        for (int i = N - k; i < N; i++) y[p++] = i;
        for (int i = 0; i < N; i++) if (sa[i] >= k) y[p++] = sa[i] - k;
        for (int i = 0; i < m; i++) cnt[i] = 0;
        for (int i = 0; i < N; i++) cnt[x[y[i]]]++;
        for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
        for (int i = N - 1; i >= 0; i--) sa[--cnt[x[y[i]]]] = y[i];
        swap(x, y);
        p = 1; x[sa[0]] = 0;
        for (int i = 1; i < N; i++) {
            if (y[sa[i]] != y[sa[i - 1]] || (sa[i] + k < N ? y[sa[i] + k] : -1) != (sa[i - 1] + k < N ? y[sa[i - 1] + k] : -1)) p++;
            x[sa[i]] = p - 1;
        }
        if (p >= N) break;
        m = p;
    }
    if (x != rk) memcpy(rk, x, sizeof(int) * N);
    for (int i = 0; i < N; i++) rk[sa[i]] = i;
}

void buildHeight(const unsigned char *s, int N) {
    int k = 0;
    height_[0] = 0;
    // rank array rk 已知
    for (int i = 0; i < N; i++) {
        if (rk[i] == 0) { k = 0; continue; }
        int j = sa[rk[i] - 1];
        while (i + k < N && j + k < N && s[i + k] == s[j + k]) k++;
        height_[rk[i]] = k;
        if (k) k--;
    }
}

static char s1[MAXN], s2[MAXN];
static unsigned char t[MAXN];
static int col[MAXN];       // 1: s1 后缀, 2: s2 后缀, 0: 分隔符
static long long pre0[MAXN], pre1[MAXN];

int main() {
    if (scanf("%s", s1) != 1) return 0;
    if (scanf("%s", s2) != 1) return 0;
    int n1 = (int)strlen(s1), n2 = (int)strlen(s2);
    n = n1 + 1 + n2;
    for (int i = 0; i < n1; i++) t[i] = (unsigned char)s1[i];
    t[n1] = (unsigned char)1;           // 分隔符, 比任何小写字母都小且唯一
    for (int i = 0; i < n2; i++) t[n1 + 1 + i] = (unsigned char)s2[i];
    buildSA(t, n);
    buildHeight(t, n);
    // col 按 sa 顺序
    for (int i = 0; i < n; i++) {
        if (sa[i] < n1) col[i] = 1;
        else if (sa[i] > n1) col[i] = 2;
        else col[i] = 0;
    }
    // 前缀计数 (按 sa 顺序的位置)
    pre0[0] = pre1[0] = 0;
    for (int i = 0; i < n; i++) {
        pre0[i + 1] = pre0[i] + (col[i] == 1 ? 1 : 0);
        pre1[i + 1] = pre1[i] + (col[i] == 2 ? 1 : 0);
    }
    // h[k] = height_[k] for k>=1; 位置 k 的左侧边界 a, 右侧边界 b
    vector<int> st;
    vector<int> A(n + 1), B(n + 1);
    st.clear();
    for (int k = 1; k < n; k++) {
        while (!st.empty() && height_[st.back()] > height_[k]) st.pop_back();
        A[k] = st.empty() ? 0 : st.back();
        st.push_back(k);
    }
    st.clear();
    for (int k = n - 1; k >= 1; k--) {
        while (!st.empty() && height_[st.back()] >= height_[k]) st.pop_back();
        B[k] = st.empty() ? n : st.back();
        st.push_back(k);
    }
    long long ans = 0;
    for (int k = 1; k < n; k++) {
        int h = height_[k];
        if (h == 0) continue;
        int a = A[k], b = B[k];
        long long L1 = pre0[k] - pre0[a];        // [a, k-1] 中 s1 后缀数
        long long L2 = pre1[k] - pre1[a];
        long long R1 = pre0[b] - pre0[k];        // [k, b-1]
        long long R2 = pre1[b] - pre1[k];
        ans += (long long)h * (L1 * R2 + L2 * R1);
    }
    printf("%lld\n", ans);
    return 0;
}
