#include <bits/stdc++.h>
using namespace std;
long long f[5010];
void advance_row(int n, int m)
{
    for (int j = n; j >= 1; --j)
        f[j] = (f[j - 1] + j * f[j]) % m;
    f[0] = 0;
}
long long a[5010], b[5010];
int main()
{
    int n, q, m;
    cin >> n >> q >> m;
    f[0] = 1 % m;
    for (int i = 1; i <= n - 2; ++i)
        advance_row(i, m);
    copy(f, f + n + 1, a);
    advance_row(n - 1, m);
    copy(f, f + n + 1, b);
    advance_row(n, m);
    long long c = 1LL * n * (n - 1) * (n - 2) / 6 % m;
    while (q--)
    {
        int k;
        scanf("%d", &k);
        long long u = a[k], v = 3 * (b[k] - u + m) % m;
        long long w = (f[k] - u - v + 2LL * m) % m;
        printf("%lld %lld %lld\n", c * u % m, c * v % m, c * w % m);
    }
}
