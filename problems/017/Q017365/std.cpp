#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
int f[51][51], g[51][51];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    f[a][b] = 1;
    long long ans = 0;
    for (int t = 1; t <= n; ++t)
    {
        ans = ans * 2 % mod;
        memset(g, 0, sizeof(g));
        for (int h = 0; h < 2; ++h)
        {
            int z, u = 0, v = 0;
            cin >> z;
            while (z % 2 == 0)
                z /= 2, ++u;
            while (z % 3 == 0)
                z /= 3, ++v;
            for (int i = 1; i <= a; ++i)
            {
                for (int j = 1; j <= b; ++j)
                {
                    int x = i - u, y = j - v;
                    if (x > 0 && y > 0)
                        g[x][y] = (g[x][y] + f[i][j]) % mod;
                    else if (x <= 0 && y <= 0)
                        ans = (ans + f[i][j]) % mod;
                }
            }
        }
        memcpy(f, g, sizeof(f));
    }
    cout << ans * power((mod + 1) / 2, n) % mod;
}
