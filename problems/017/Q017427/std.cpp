#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
int f[N], g[N], p[N];
void add(int i, int d)
{
    int v = f[d] + 1;
    if (p[d] == i - 1)
        v -= g[d];
    if (v < 0)
        v += mod;
    if (v >= mod)
        v -= mod;
    f[d] = (f[d] + v) % mod;
    p[d] = i;
    g[d] = v;
}
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        m = max(m, x);
        for (int j = 1; j * j <= x; ++j)
        {
            if (x % j)
                continue;
            add(i, j);
            if (j * j != x)
                add(i, x / j);
        }
    }
    for (int d = m; d >= 1; --d)
    {
        for (int j = d + d; j <= m; j += d)
        {
            f[d] -= f[j];
            if (f[d] < 0)
                f[d] += mod;
        }
    }
    for (int d = 1; d <= m; ++d)
        cout << f[d] << " ";
}
