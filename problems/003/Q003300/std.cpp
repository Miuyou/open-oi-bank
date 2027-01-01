#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long inf = 1LL << 60;
long long f[N][N];
int w[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    memset(w, -1, sizeof w);
    for (int i = 1; i < n; ++i)
        w[i][i + 1] = 0;
    w[1][n] = 0;
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        w[u][v] = c;
    }
    for (int len = 2; len < n; ++len)
    {
        for (int l = 1; l + len <= n; ++l)
        {
            int r = l + len;
            f[l][r] = inf;
            if (w[l][r] < 0)
                continue;
            for (int k = l + 1; k < r; ++k)
            {
                if (f[l][k] == inf || f[k][r] == inf)
                    continue;
                f[l][r] = min(f[l][r], f[l][k] + f[k][r] + w[l][r]);
            }
        }
    }
    if (f[1][n] == inf)
        cout << -1;
    else
        cout << f[1][n];
}
