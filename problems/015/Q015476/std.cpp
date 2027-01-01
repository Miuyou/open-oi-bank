#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int p[N], a[N], f[N][4];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> b;
        f[i][a[i] + 2 * b] = 1;
    }
    for (int i = n; i >= 2; --i)
    {
        int x = p[i], g[4] = {};
        for (int s = 0; s < 4; ++s)
        {
            for (int t = 0; t < 4; ++t)
            {
                int v = 1LL * f[x][s] * f[i][t] % mod;
                if (t == 3)
                    g[s] = (g[s] + v) % mod;
                if (!(s & t))
                    g[s + t] = (g[s + t] + v) % mod;
            }
        }
        copy(g, g + 4, f[x]);
    }
    cout << f[1][3];
}
