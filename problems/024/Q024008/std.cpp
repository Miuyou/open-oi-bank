#include <bits/stdc++.h>
using namespace std;
const int N = 510, M = 1 << 20, mod = 998244353;
int a[N], g[N][2], t[100010];
int pass(int d, int temp)
{
    if (d <= 0)
        return M;
    int h = (d - 1) / temp + 1;
    return h > 20 ? 0 : 1 << (20 - h);
}
void add(int &x, int v, int k)
{
    x = (x + 1LL * v * k) % mod;
}
int f[N], z[N], avoid[100010];
int power(long long x, int b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * x % mod;
        x = x * x % mod;
        b >>= 1;
    }
    return r;
}
int main()
{
    int n, q, s, y;
    cin >> n >> q >> s >> y;
    for (int i = 1; i <= q; ++i)
        cin >> t[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> g[i][0] >> g[i][1];
    f[s] = avoid[0] = 1;
    for (int i = 1; i <= q; ++i)
    {
        memset(z, 0, sizeof z);
        for (int x = 1; x <= n; ++x)
        {
            for (int v : g[x])
            {
                int c = pass(a[v] - a[x], t[i]);
                if (v != y)
                    add(z[v], f[x], c);
                add(z[x], f[x], M - c);
            }
        }
        for (int x = 1; x <= n; ++x)
        {
            f[x] = z[x];
            add(avoid[i], f[x], 1);
        }
    }
    int total = power(2 * M, q);
    for (int k = 1; k <= q; ++k)
    {
        int bad = 1LL * power(avoid[k], q / k) * avoid[q % k] % mod;
        cout << (total - bad + mod) % mod << " ";
    }
}
