#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, a[N], b[N], c[N];
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n / i; ++j)
            c[i * j] = (c[i * j] + 1LL * a[i] * b[j]) % mod;
    for (int i = 1; i <= n; ++i)
        printf("%d ", c[i]);
}
