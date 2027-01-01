#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[2][2];
int main()
{
    int n;
    string a;
    cin >> n >> a;
    if (a[0] > '1')
    {
        cout << 0;
        return 0;
    }
    f[a[0] - '0'][0] = 1;
    int l = 1, r = n;
    while (l < r)
    {
        long long g[2][2] = {};
        for (int u = 0; u <= 1; ++u)
        {
            for (int v = 0; v <= 1; ++v)
            {
                for (int z = 0; z <= 18; ++z)
                {
                    if ((z + v) % 10 != a[r] - '0')
                        continue;
                    int x = a[l] - '0' + 10 * u - z, y = (z + v) / 10;
                    if (x < 0 || x > 1)
                        continue;
                    g[x][y] = (g[x][y] + f[u][v] * min(z + 1, 19 - z)) % mod;
                }
            }
        }
        memcpy(f, g, sizeof(f));
        ++l;
        --r;
    }
    long long ans = 0;
    for (int u = 0; u <= 1; ++u)
    {
        for (int v = 0; v <= 1; ++v)
        {
            if (l > r)
            {
                if (u == v)
                    ans += f[u][v];
            }
            else
            {
                for (int d = 0; d <= 9; ++d)
                    if (2 * d + v == a[l] - '0' + 10 * u)
                        ans += f[u][v];
            }
        }
    }
    cout << ans % mod;
}
