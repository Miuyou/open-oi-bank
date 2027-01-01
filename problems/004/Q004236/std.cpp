#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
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
long long a[305][305];
long long det(int n)
{
    long long ans = 1;
    for (int j = 1; j <= n; ++j)
    {
        int p = j;
        while (p <= n && !a[p][j])
            ++p;
        if (p > n)
            return 0;
        if (p != j)
        {
            swap(a[p], a[j]);
            ans = (mod - ans) % mod;
        }
        ans = ans * a[j][j] % mod;
        long long inv = power(a[j][j], mod - 2);
        for (int i = j + 1; i <= n; ++i)
        {
            long long k = a[i][j] * inv % mod;
            for (int h = j; h <= n; ++h)
                a[i][h] = (a[i][h] - k * a[j][h] % mod + mod) % mod;
        }
    }
    return ans;
}
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    while (m--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        if (u == r || u == v)
            continue;
        u -= u > r;
        ++a[u][u];
        if (v != r)
        {
            v -= v > r;
            --a[u][v];
        }
    }
    for (int i = 1; i < n; ++i)
        for (int j = 1; j < n; ++j)
            a[i][j] = (a[i][j] + mod) % mod;
    cout << det(n - 1);
}
