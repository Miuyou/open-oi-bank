#include <bits/stdc++.h>
using namespace std;
const int N = 7800;
const int mod = 1000000007;
int f[2][N];
char a[105][10];
int main()
{
    int n, m, k, w = 1, u = 0;
    cin >> n >> m >> k;
    int b = k + 2;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int j = 0; j < m; ++j)
        w *= b;
    f[0][0] = 1;
    for (int i = 0; i < n; ++i)
    {
        int p = 1;
        for (int j = 0; j < m; ++j, p *= b)
        {
            fill(f[u ^ 1], f[u ^ 1] + w, 0);
            for (int s = 0; s < w; ++s)
            {
                if (!f[u][s])
                    continue;
                int x = s / p % b, y = j ? s / (p / b) % b : 0, t = s - x * p;
                if (a[i][j] != '.')
                    f[u ^ 1][t] = (f[u ^ 1][t] + f[u][s]) % mod;
                if (a[i][j] != '#')
                {
                    int z = (!i && !j) ? 1 : min(k + 1, x + y);
                    int r = t + z * p;
                    f[u ^ 1][r] = (f[u ^ 1][r] + f[u][s]) % mod;
                }
            }
            u ^= 1;
        }
    }
    int ans = 0;
    for (int s = 0; s < w; ++s)
    {
        if (s / (w / b) == k)
            ans = (ans + f[u][s]) % mod;
    }
    cout << ans;
}
