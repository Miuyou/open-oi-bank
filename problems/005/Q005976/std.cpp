#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N], f[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
        {
            f[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= f[i] && i <= n / p[j]; ++j)
            f[i * p[j]] = p[j];
    }
}
int n, mod, a[N], c[N], e[N], mx;
long long power(long long x, int k)
{
    long long v = 1;
    while (k)
    {
        if (k & 1)
            v = v * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return v;
}
int main()
{
    cin >> n >> mod;
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        while (a[i] % mod == 0)
        {
            a[i] /= mod;
            ++e[i];
        }
        mx = max(mx, e[i]);
        m = max(m, a[i]);
    }
    init(m);
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int t = f[x], k = 0;
            while (x % t == 0)
            {
                x /= t;
                ++k;
            }
            c[t] = max(c[t], k);
        }
    }
    long long s = 1, ans = 0;
    for (int i = 2; i <= m; ++i)
        if (c[i])
            s = s * power(i, c[i]) % mod;
    for (int i = 1; i <= n; ++i)
        if (e[i] == mx)
            ans = (ans + s * power(a[i], mod - 2)) % mod;
    cout << ans;
}
