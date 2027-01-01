#include <bits/stdc++.h>
using namespace std;
const int N = 310;
long long d[N][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            cin >> d[i][j];
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        }
    }
    while (q--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        int cnt = 0;
        long long ans = 0;
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                long long t = d[i][u] + w + d[v][j];
                if (t < d[i][j])
                {
                    ++cnt;
                    ans += d[i][j] - t;
                    d[i][j] = t;
                }
            }
        }
        cout << cnt << " " << ans << "\n";
    }
}
