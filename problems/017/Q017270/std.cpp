#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
struct state
{
    long long t, b;
};
state f[2][26][26][31];
int a[101][26], w[101][26];
void update(state &s, long long t, long long b)
{
    if (t < s.t || (t == s.t && b > s.b))
        s = {t, b};
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> w[i][j];
    for (int i = 1; i <= n; ++i)
    {
        int h = i & 1;
        for (int x = 1; x < m; ++x)
            for (int y = x + 1; y <= m; ++y)
                for (int r = 1; r <= 30; ++r)
                    f[h][x][y][r] = {inf, 0};
        if (i == 1)
        {
            f[h][1][m][max(a[1][1], a[1][m])] = {0, 0};
            continue;
        }
        for (int x = 1; x < m; ++x)
        {
            for (int y = x + 1; y <= m; ++y)
            {
                for (int r = 1; r <= 30; ++r)
                {
                    state s = f[h ^ 1][x][y][r];
                    if (s.t == inf)
                        continue;
                    for (int u = max(1, x - 1); u <= min(m, x + 1); ++u)
                    {
                        for (int v = max(u + 1, y - 1); v <= min(m, y + 1); ++v)
                        {
                            long long z = w[i][u] + w[i][v];
                            long long q = max(0LL, (z - s.b + r - 1) / r);
                            int p = max({r, a[i][u], a[i][v]});
                            update(f[h][u][v][p], s.t + q + 1, s.b + q * r - z);
                        }
                    }
                }
            }
        }
    }
    state ans = {inf, 0};
    for (int r = 1; r <= 30; ++r)
    {
        state s = f[n & 1][1][m][r];
        update(ans, s.t, s.b);
    }
    cout << ans.t << " " << ans.b;
}
