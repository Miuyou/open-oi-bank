#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int n, mat[N], pre[N];
long long a[N][N], lx[N], ly[N], d[N];
bool vis[N];
void km(int r)
{
    fill(d + 1, d + n + 1, 1LL << 60);
    memset(vis, 0, sizeof vis);
    int y = 0;
    mat[0] = r;
    do
    {
        vis[y] = 1;
        int x = mat[y], t = 0;
        long long delta = 1LL << 60;
        for (int i = 1; i <= n; ++i)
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
        for (int i = 0; i <= n; ++i)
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
    cin >> n;
    const long long bad = -(1LL << 45);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            long long w;
            cin >> w;
            a[i][j] = w < 0 ? bad : -w;
        }
    for (int i = 1; i <= n; ++i)
        km(i);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long w = a[mat[i]][i];
        if (w == bad)
        {
            cout << -1;
            return 0;
        }
        ans -= w;
    }
    cout << ans;
}
