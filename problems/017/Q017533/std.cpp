#include <bits/stdc++.h>
using namespace std;
const int N = 22;
int n, m, k, a[N][N];
long long s, ans;
vector<pair<int, long long>> f[N][2];
void dfs(int x, int y, int step, int d, int c, long long v, int w)
{
    if (!step)
    {
        if (w == 1)
            f[x][d].push_back({c, v});
        else
        {
            for (int i = 0; i < 2; ++i)
            {
                int b = i != d;
                auto p = make_pair(k - c - b, s - v - b * a[x][y]);
                auto &z = f[x][i];
                ans += upper_bound(z.begin(), z.end(), p) - lower_bound(z.begin(), z.end(), p);
            }
        }
        return;
    }
    for (int i = 0; i < 2; ++i)
    {
        int u = x + w * i, t = y + w * (1 - i);
        if (u < 1 || u > n || t < 1 || t > m)
            continue;
        int b = d != -1 && d != i;
        dfs(u, t, step - 1, i, c + b, v + b * a[x][y], w);
    }
}
int main()
{
    cin >> n >> m >> k >> s;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    int len = n + m - 2;
    dfs(1, 1, len / 2, -1, 0, 0, 1);
    for (int x = 1; x <= n; ++x)
        for (auto &z : f[x])
            sort(z.begin(), z.end());
    dfs(n, m, len - len / 2, -1, 0, 0, -1);
    cout << ans;
}
