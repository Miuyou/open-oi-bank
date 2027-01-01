#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int n, m, k, mat[N], pre[N];
long long a[N][N], lx[N], ly[N], d[N];
bool vis[N];
void km(int r)
{
    fill(d + 1, d + k + 1, 1LL << 60);
    memset(vis, 0, sizeof vis);
    int y = 0;
    mat[0] = r;
    do
    {
        vis[y] = 1;
        int x = mat[y], t = 0;
        long long delta = 1LL << 60;
        for (int i = 1; i <= k; ++i)
            if (!vis[i])
            {
                long long w = lx[x] + ly[i] - a[x][i];
                if (w < d[i])
                {
                    d[i] = w;
                    pre[i] = y;
                }
                if (d[i] < delta)
                {
                    delta = d[i];
                    t = i;
                }
            }
        for (int i = 0; i <= k; ++i)
        {
            if (vis[i])
            {
                lx[mat[i]] -= delta;
                ly[i] += delta;
            }
            else
                d[i] -= delta;
        }
        y = t;
    } while (mat[y]);
    while (y)
    {
        mat[y] = mat[pre[y]];
        y = pre[y];
    }
}
int main()
{
    cin >> n >> m;
    k = n + m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j];
            a[i][j] = a[i][j] * (k + 1) + 1;
            lx[i] = max(lx[i], a[i][j]);
        }
    for (int i = 1; i <= k; ++i)
        km(i);
    long long ans = 0;
    for (int i = 1; i <= k; ++i)
        ans += a[mat[i]][i];
    cout << ans / (k + 1) << ' ' << ans % (k + 1);
}
