#include <bits/stdc++.h>
using namespace std;
const int N = 510, mod = 998244353;
int n, m, h, a[N][N][4], s[N][N];
long long b[N][N];
int dx[] = {0, 1, 1, 1, 0, -1, -1, -1};
int dy[] = {1, 0, -1, 1, -1, 0, 1, -1};
long long solve(int x, int y)
{
    queue<pair<int, int>> q;
    q.push({x, y});
    s[x][y] = 1;
    long long l = 0, r = h;
    while (!q.empty())
    {
        auto [i, j] = q.front();
        q.pop();
        long long t = b[i][j];
        if (s[i][j] == 1)
        {
            l = max(l, -t);
            r = min(r, h - t);
        }
        else
        {
            l = max(l, t - h);
            r = min(r, t);
        }
        for (int k = 0; k < 8; ++k)
        {
            int u = i + dx[k], v = j + dy[k];
            if (u < 1 || u > n || v < 1 || v > m)
                continue;
            int w = k < 4 ? a[i][j][k] : a[u][v][k - 4];
            if (w < 0)
                continue;
            if (!s[u][v])
            {
                s[u][v] = -s[i][j];
                b[u][v] = w - t;
                q.push({u, v});
            }
            else
            {
                int c = s[i][j] + s[u][v];
                long long d = w - t - b[u][v];
                if (!c)
                {
                    if (d)
                        return 0;
                }
                else
                {
                    if (d % c)
                        return 0;
                    l = max(l, d / c);
                    r = min(r, d / c);
                }
            }
        }
    }
    return max(0LL, r - l + 1);
}
int main()
{
    cin >> n >> m >> h;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            for (int k = 0; k < 4; ++k)
                cin >> a[i][j][k];
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (s[i][j])
                continue;
            long long v = solve(i, j);
            if (!v)
            {
                cout << 0 << "\n";
                return 0;
            }
            ans = ans * v % mod;
        }
    }
    cout << ans << "\n";
}
