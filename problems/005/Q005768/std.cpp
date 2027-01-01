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

long long solve()
{
    memset(mat, 0, sizeof mat);
    memset(lx, 0, sizeof lx);
    memset(ly, 0, sizeof ly);
    for (int i = 1; i <= n; ++i)
    {
        lx[i] = *max_element(a[i] + 1, a[i] + n + 1);
        km(i);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += a[mat[i]][i];
    return ans;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    long long mx = solve();
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            a[i][j] = -a[i][j];
    cout << -solve() << " " << mx;
}
