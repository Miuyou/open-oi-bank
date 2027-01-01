#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10, K = 6 + 1;
int n, m, k, p, a[N], b[N];
int w[K][K], u[K], v[K];
long long f[N][N], pre[N];

void work(int len)
{
    for (int x = 1; x <= k; ++x)
    {
        for (int y = 1; y <= k; ++y)
            cin >> w[x][y];
        cin >> u[x] >> v[x];
    }
    for (int j = 1; j <= m; ++j)
        f[0][j] = f[0][j - 1] - v[b[j]];
    for (int i = 1; i <= len; ++i)
    {
        f[i][0] = f[i - 1][0] - u[a[i]];
        for (int j = 1; j <= m; ++j)
        {
            f[i][j] = max(f[i - 1][j] - u[a[i]], f[i][j - 1] - v[b[j]]);
            f[i][j] = max(f[i][j], f[i - 1][j - 1] + w[a[i]][b[j]]);
        }
    }
}

int main()
{
    cin >> n >> m >> k >> p;
    char c;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c;
        a[i] = c - 'A' + 1;
    }
    for (int j = 1; j <= m; ++j)
    {
        cin >> c;
        b[j] = c - 'A' + 1;
    }
    work(p);
    for (int j = 0; j <= m; ++j)
        pre[j] = f[p][j];
    reverse(a + 1, a + n + 1);
    reverse(b + 1, b + m + 1);
    work(n - p);
    for (int j = 0; j <= m; ++j)
        cout << pre[j] + f[n - p][m - j] << (j == m ? '\n' : ' ');
    return 0;
}
