// Luogu P1249 Maximum product
// Split n into distinct natural numbers summing to n so that their
// product is maximal, then print the sorted split and the product.
// For n >= 5 take 2,3,4,... while the sum still fits, then spread
// the remainder by adding 1 to the largest parts from the back.
#include <cstdio>
#include <vector>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n < 5) {
        printf("%d\n%d\n", n, n);
        return 0;
    }
    vector<int> a;
    int sum = 0;
    for (int i = 2; sum + i <= n; i++) {
        a.push_back(i);
        sum += i;
    }
    int r = n - sum;
    int cnt = (int)a.size();
    while (r > 0) {
        for (int i = cnt - 1; i >= 0 && r > 0; i--) {
            a[i]++;
            r--;
        }
    }
    for (int i = 0; i < cnt; i++) {
        if (i) putchar(' ');
        printf("%d", a[i]);
    }
    putchar('\n');
    vector<int> prod;
    prod.push_back(1);
    for (int i = 0; i < cnt; i++) {
        int carry = 0;
        for (size_t j = 0; j < prod.size(); j++) {
            int cur = prod[j] * a[i] + carry;
            prod[j] = cur % 10;
            carry = cur / 10;
        }
        while (carry > 0) {
            prod.push_back(carry % 10);
            carry /= 10;
        }
    }
    for (int j = (int)prod.size() - 1; j >= 0; j--) putchar('0' + prod[j]);
    putchar('\n');
    return 0;
}
