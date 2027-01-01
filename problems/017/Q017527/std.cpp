#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 998244353;
int a[N], t[N], f[N], m;
void change(int v, int d)
{
    if (v > m)
        return;
    if (!v)
    {
        int w = d == 1 ? 3 : 332748118;
        for (int i = 0; i <= m; ++i)
            f[i] = 1LL * f[i] * w % mod;
        return;
    }
    if (d == 1)
    {
        for (int i = m; i >= v; --i)
        {
            f[i] = (f[i] + f[i - v]) % mod;
            if (i >= v * 2)
                f[i] = (f[i] + f[i - v * 2]) % mod;
        }
    }
    else
    {
        for (int i = v; i <= m; ++i)
        {
            f[i] = (f[i] - f[i - v] + mod) % mod;
            if (i >= v * 2)
                f[i] = (f[i] - f[i - v * 2] + mod) % mod;
        }
    }
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n - k + 1; ++i)
    {
        cin >> t[i];
        m = max(m, t[i]);
    }
    f[0] = 1;
    for (int i = 1; i <= k; ++i)
        change(a[i], 1);
    for (int i = 1; i <= n - k + 1; ++i)
    {
        if (i > 1)
        {
            change(a[i - 1], -1);
            change(a[i + k - 1], 1);
        }
        cout << f[t[i]] << (i == n - k + 1 ? '\n' : ' ');
    }
}
