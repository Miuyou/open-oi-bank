#include <bits/stdc++.h>
using namespace std;
int mod;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
const int N = 305;
long long a[N][N * 2];
int pos[N];
int reduce_rows(int n, int m, int w)
{
    int r = 0;
    for (int j = 1; j <= m; ++j)
    {
        int p = r + 1;
        while (p <= n && !a[p][j])
            ++p;
        if (p > n)
            continue;
        ++r;
        pos[r] = j;
        swap(a[r], a[p]);
        long long t = power(a[r][j], mod - 2);
        for (int h = j; h <= w; ++h)
            a[r][h] = a[r][h] * t % mod;
        for (int i = 1; i <= n; ++i)
        {
            if (i == r || !a[i][j])
                continue;
            long long k = a[i][j];
            for (int h = j; h <= w; ++h)
                a[i][h] = (a[i][h] - k * a[r][h] % mod + mod) % mod;
        }
    }
    return r;
}
bool inverse(int n)
{
    for (int i = 1; i <= n; ++i)
        a[i][n + i] = 1;
    return reduce_rows(n, n, 2 * n) == n;
}
int main()
{
    int n, q;
    cin >> n >> mod >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    inverse(n);
    while (q--)
    {
        int i, j, x, y;
        long long v;
        scanf("%d%d%lld%d%d", &i, &j, &v, &x, &y);
        long long d = (1 + v * a[j][i + n]) % mod;
        if (!d)
        {
            puts("NONE");
            continue;
        }
        long long t = v * a[x][i + n] % mod * a[j][y + n] % mod * power(d, mod - 2) % mod;
        printf("%lld\n", (a[x][y + n] - t + mod) % mod);
    }
}
