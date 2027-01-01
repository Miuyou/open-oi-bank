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
int f[N][2], z[N][2];
int main()
{
    int n, q, s, y;
    cin >> n >> q >> s >> y;
    for (int i = 1; i <= q; ++i)
        cin >> t[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> g[i][0] >> g[i][1];
    f[s][0] = 1;
    for (int i = 1; i <= q; ++i)
    {
        memset(z, 0, sizeof z);
        for (int x = 1; x <= n; ++x)
        {
            for (int v : g[x])
            {
                int c = pass(a[v] - a[x], t[i]);
                for (int b = 0; b < 2; ++b)
                {
                    add(z[v][b || (v == y)], f[x][b], c);
                    add(z[x][b], f[x][b], M - c);
                }
            }
        }
        memcpy(f, z, sizeof f);
    }
    int ans = 0;
    for (int x = 1; x <= n; ++x)
        add(ans, f[x][1], 1);
    cout << ans << " " << f[y][1];
}
