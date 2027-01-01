#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int a[200005], f[N];
int main()
{
    int q, m, n = 1;
    scanf("%d%d", &q, &m);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    sieve(n);
    fill(f + 1, f + n + 1, 1);
    for (int p = 2; p <= n; ++p)
    {
        if (bad[p])
            continue;
        f[p] = p - 1;
        for (int i = p; i <= n / p; i *= p)
            f[i * p] = p;
    }
    f[1] %= m;
    for (int i = 2; i <= n; ++i)
        f[i] = 1LL * f[i - 1] * f[i] % m;
    for (int i = 1; i <= q; ++i)
        printf("%d\n", f[a[i]]);
}
