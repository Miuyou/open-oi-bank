#include <bits/stdc++.h>
using namespace std;
const int N = 105, mod = 1000000007;
int f[2][N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0][m + 1][m + 1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a[2], t = i % 2;
        cin >> a[0] >> a[1];
        for (int u = 1; u <= m + 1; ++u)
            fill(f[t][u] + 1, f[t][u] + m + 2, 0);
        for (int u = 1; u <= m + 1; ++u)
            for (int v = u; v <= m + 1; ++v)
            {
                int c = f[1 - t][u][v];
                if (!c)
                    continue;
                for (int j = 0; j < 2; ++j)
                {
                    int x = a[j];
                    if ((j && x == a[0]) || x > v)
                        continue;
                    if (x <= u)
                        f[t][x][v] = (f[t][x][v] + c) % mod;
                    else
                        f[t][u][x] = (f[t][u][x] + c) % mod;
                }
            }
    }
    int ans = 0;
    for (int u = 1; u <= m + 1; ++u)
        for (int v = u; v <= m + 1; ++v)
            ans = (ans + f[n % 2][u][v]) % mod;
    cout << ans;
}
