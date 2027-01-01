#include <bits/stdc++.h>
using namespace std;
const int N = 330;
const int mod = 1000000007;
long long d[N], f[N][N], g[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i <= n; ++i)
        cin >> d[i];
    for (int i = 1; i <= n; ++i)
        g[i][i] = 1;
    for (int len = 2; len <= n; ++len)
    {
        for (int i = 1; i + len - 1 <= n; ++i)
        {
            int j = i + len - 1;
            f[i][j] = 1e18;
            for (int k = i; k < j; ++k)
            {
                long long t = f[i][k] + f[k + 1][j] + d[i - 1] * d[k] * d[j];
                long long cnt = g[i][k] * g[k + 1][j] % mod;
                if (t < f[i][j])
                {
                    f[i][j] = t;
                    g[i][j] = cnt;
                }
                else if (t == f[i][j])
                    g[i][j] = (g[i][j] + cnt) % mod;
            }
        }
    }
    cout << f[1][n] << " " << g[1][n];
}
