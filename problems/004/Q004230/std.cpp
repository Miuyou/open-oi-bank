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
long long g[N][N];
int main()
{
    int n, d;
    cin >> n >> d >> mod;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= d; ++j)
            cin >> a[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            for (int k = 1; k <= d; ++k)
                g[i][j] = (g[i][j] + a[i][k] * a[j][k]) % mod;
    int r = reduce_rows(n, d, d);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            a[i][j] = g[i][j];
    int t = reduce_rows(n, n, n);
    int p = mod;
    mod = 1000000007;
    cout << power(p, r - t);
}
