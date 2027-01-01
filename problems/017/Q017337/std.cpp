#include <bits/stdc++.h>
using namespace std;
int n, m;
string a;
long long k, f[961][256];
int hor(int i, int s)
{
    if (i % m == m - 1 || a[i + 1] == '#' || (s & 2))
        return -1;
    return (s >> 1) | 1;
}
int ver(int i, int s)
{
    if (i + m >= n * m || a[i + m] == '#')
        return -1;
    return (s >> 1) | (1 << (m - 1));
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i)
    {
        string t;
        cin >> t;
        a += t;
    }
    f[n * m][0] = 1;
    for (int i = n * m - 1; i >= 0; --i)
    {
        for (int s = 0; s < (1 << m); ++s)
        {
            if (a[i] == '#' || (s & 1))
            {
                f[i][s] = f[i + 1][s >> 1];
                continue;
            }
            int x = hor(i, s), y = ver(i, s);
            long long v = 0;
            if (x >= 0)
                v += f[i + 1][x];
            if (y >= 0)
                v += f[i + 1][y];
            f[i][s] = min(k, v);
        }
    }
    if (f[0][0] < k)
    {
        cout << -1;
        return 0;
    }
    int s = 0;
    for (int i = 0; i < n * m; ++i)
    {
        if (a[i] == '#' || (s & 1))
        {
            s >>= 1;
            continue;
        }
        int x = hor(i, s);
        long long v = x < 0 ? 0 : f[i + 1][x];
        if (k <= v)
        {
            cout << 'H';
            s = x;
        }
        else
        {
            k -= v;
            cout << 'V';
            s = ver(i, s);
        }
    }
}
