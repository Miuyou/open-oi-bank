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
long long b[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> mod >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m + 1; ++j)
            scanf("%lld", &a[i][j]);
    int r = reduce_rows(n, m, m + 1);
    while (q--)
    {
        for (int j = 1; j <= m; ++j)
            scanf("%lld", &b[j]);
        long long v = 0;
        for (int i = 1; i <= r; ++i)
        {
            long long k = b[pos[i]];
            v = (v + k * a[i][m + 1]) % mod;
            for (int j = pos[i]; j <= m; ++j)
                b[j] = (b[j] - k * a[i][j] % mod + mod) % mod;
        }
        bool ok = true;
        for (int j = 1; j <= m; ++j)
            if (b[j])
                ok = false;
        if (ok)
            printf("%lld\n", v);
        else
            puts("?");
    }
}
