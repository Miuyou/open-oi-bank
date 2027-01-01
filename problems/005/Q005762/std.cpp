#include <bits/stdc++.h>
using namespace std;
const int N = 310, p = 998244353;
long long a[N][N];
long long inv(long long x)
{
    long long t = 1;
    for (int i = p - 2; i; i >>= 1, x = x * x % p)
        if (i & 1)
            t = t * x % p;
    return t;
}
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    while (m--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        if (y == r)
            continue;
        if (y == n)
            y = r;
        bool from = x == r;
        if (x == n)
            x = r;
        a[y][y] = (a[y][y] + w) % p;
        if (!from)
            a[y][x] = (a[y][x] - w + 2LL * p) % p;
    }
    long long ans = 1;
    for (int i = 1; i < n; ++i)
    {
        int j = i;
        while (j < n && !a[j][i])
            ++j;
        if (j == n)
        {
            cout << 0;
            return 0;
        }
        if (i != j)
        {
            swap(a[i], a[j]);
            ans = p - ans;
        }
        ans = ans * a[i][i] % p;
        long long d = inv(a[i][i]);
        for (int k = i + 1; k < n; ++k)
            if (a[k][i])
            {
                long long x = d * a[k][i] % p;
                for (int u = i; u < n; ++u)
                    a[k][u] = (a[k][u] - x * a[i][u] % p + p) % p;
            }
    }
    cout << ans;
}
