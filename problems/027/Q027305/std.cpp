#include <bits/stdc++.h>
using namespace std;
using Wide = __int128_t;
const int M = 19, L = 46;
int n, m, h[M], c[L], w[L];
long long a[M][L], den = 1;

void pivot(int r, int j)
{
    long long p = a[r][j], sgn = p > 0 ? 1 : -1;
    for (int i = 1; i <= m; ++i)
    {
        if (i == r)
            continue;
        long long t = a[i][j];
        for (int k = 0; k <= n + 2 * m; ++k)
            a[i][k] = sgn * (Wide(a[i][k]) * p - Wide(t) * a[r][k]) / den;
    }
    for (int k = 0; k <= n + 2 * m; ++k)
        a[r][k] *= sgn;
    den = abs(p);
    h[r] = j;
}

bool solve(int lim)
{
    while (true)
    {
        int j = 1;
        for (; j <= lim; ++j)
        {
            long long d = den * w[j];
            for (int i = 1; i <= m; ++i)
                d -= w[h[i]] * a[i][j];
            if (d > 0)
                break;
        }
        if (j > lim)
            return true;
        int r = 0;
        for (int i = 1; i <= m; ++i)
        {
            if (a[i][j] <= 0)
                continue;
            Wide x = Wide(a[i][0]) * a[r][j], y = Wide(a[r][0]) * a[i][j];
            if (!r || x < y || (x == y && h[i] < h[r]))
                r = i;
        }
        if (!r)
            return false;
        pivot(r, j);
    }
}

int main()
{
    cin >> n >> m;
    for (int j = 1; j <= n; ++j)
        cin >> c[j];
    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
        cin >> a[i][0];
        h[i] = n + i;
        a[i][h[i]] = 1;
        if (a[i][0] < 0)
        {
            for (int j = 0; j <= n + m; ++j)
                a[i][j] = -a[i][j];
            h[i] = n + m + i;
            a[i][h[i]] = 1;
            w[h[i]] = -1;
        }
    }
    solve(n + 2 * m);
    for (int i = 1; i <= m; ++i)
    {
        if (h[i] <= n + m)
            continue;
        if (a[i][0])
        {
            cout << "EMPTY\n";
            return 0;
        }
        int j = 1;
        while (!a[i][j])
            ++j;
        pivot(i, j);
    }
    for (int j = 1; j <= n + m; ++j)
        w[j] = c[j];
    if (!solve(n + m))
    {
        cout << "INF\n";
        return 0;
    }
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
        ans += c[h[i]] * a[i][0];
    long long g = gcd(abs(ans), den);
    cout << ans / g << " " << den / g << "\n";
    return 0;
}
