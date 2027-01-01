#include <bits/stdc++.h>
using namespace std;
const int N = 250, mod = 1000000007;
int n, m, a[N], b[N], u[N], v[N], f[2][N][N];
void add(int &x, int y)
{
    x += y;
    if (x >= mod)
        x -= mod;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> u[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i] >> v[i];
    f[0][0][0] = 1;
    int ans = 0;
    for (int t = 0; t < n + m; ++t)
    {
        int p = t & 1, q = p ^ 1;
        memset(f[q], 0, sizeof f[q]);
        for (int i = 0; i <= n; ++i)
        {
            for (int j = 0; j <= m; ++j)
            {
                int x = f[p][i][j];
                if (!x)
                    continue;
                bool l = i < n && j >= a[i + 1] && t + 1 <= u[i + 1];
                bool r = j < m && i >= b[j + 1] && t + 1 <= v[j + 1];
                if (l)
                    add(f[q][i + 1][j], x);
                if (r)
                    add(f[q][i][j + 1], x);
                if (l && r)
                    add(f[q][i + 1][j + 1], x);
            }
        }
        add(ans, f[q][n][m]);
    }
    cout << ans;
}
