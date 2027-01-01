#include <bits/stdc++.h>
using namespace std;
const int N = 510, mod = 1000000007;
long long a[N], p[N], f[N][N];
int g[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        p[i] = p[i - 1] + c;
    }
    for (int j = 2; j <= n; ++j)
    {
        f[1][j] = p[j - 1];
        g[1][j] = 1;
    }
    for (int j = 2; j < n; ++j)
    {
        for (int k = j + 1; k <= n; ++k)
        {
            f[j][k] = LLONG_MAX;
            for (int i = 1; i < j; ++i)
            {
                long long v = f[i][j] + p[k - 1] - p[j] + abs(a[k] - 2 * a[j] + a[i]);
                if (v < f[j][k])
                {
                    f[j][k] = v;
                    g[j][k] = g[i][j];
                }
                else if (v == f[j][k])
                    g[j][k] = (g[j][k] + g[i][j]) % mod;
            }
        }
    }
    long long ans = LLONG_MAX;
    int cnt = 0;
    for (int i = 1; i < n; ++i)
    {
        if (f[i][n] < ans)
        {
            ans = f[i][n];
            cnt = g[i][n];
        }
        else if (f[i][n] == ans)
            cnt = (cnt + g[i][n]) % mod;
    }
    cout << ans << " " << cnt;
}
