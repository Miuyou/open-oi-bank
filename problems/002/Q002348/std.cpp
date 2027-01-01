#include <bits/stdc++.h>
using namespace std;
const int N = 4005;
const int mod = 1000000007;
int w[85], f[65][N], g[65][N];
int main()
{
    int n, c, k;
    cin >> n >> c >> k;
    f[0][0] = g[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        for (int t = 1; t <= k; ++t)
        {
            for (int j = w[i]; j <= c; ++j)
            {
                f[t][j] = (f[t][j] + f[t - 1][j - w[i]]) % mod;
            }
        }
    }
    for (int t = 1; t <= k; ++t)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = w[i]; j <= c; ++j)
            {
                g[t][j] = (g[t][j] + g[t - 1][j - w[i]]) % mod;
            }
        }
    }
    cout << f[k][c] << " " << g[k][c];
}
