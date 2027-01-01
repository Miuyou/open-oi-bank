#include <bits/stdc++.h>
using namespace std;
const int N = 160;
const long long INF = 1LL << 60;
long long w[N][N], lx[N], ly[N], slack[N];
int mat[N], pre[N], to[N];
bool vis[N];
long long km(int n)
{
    for (int i = 1; i <= n; ++i)
        lx[i] = *max_element(w[i] + 1, w[i] + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        fill(slack + 1, slack + n + 1, INF);
        fill(vis, vis + n + 1, false);
        mat[0] = i;
        int j = 0;
        do
        {
            vis[j] = true;
            int x = mat[j], y = 0;
            for (int k = 1; k <= n; ++k)
            {
                if (vis[k])
                    continue;
                long long d = lx[x] + ly[k] - w[x][k];
                if (d < slack[k])
                {
                    slack[k] = d;
                    pre[k] = j;
                }
                if (!y || slack[k] < slack[y])
                    y = k;
            }
            long long delta = slack[y];
            for (int k = 0; k <= n; ++k)
            {
                if (vis[k])
                {
                    lx[mat[k]] -= delta;
                    ly[k] += delta;
                }
                else
                    slack[k] -= delta;
            }
            j = y;
        } while (mat[j]);
        while (j)
        {
            mat[j] = mat[pre[j]];
            j = pre[j];
        }
    }
    long long ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        to[mat[j]] = j;
        ans += w[mat[j]][j];
    }
    return ans;
}
int n, own[N];
long long best[N];
bool dfs(int x, long long lim)
{
    for (int y = 1; y <= n; ++y)
    {
        if (vis[y] || best[x] - w[x][y] > lim)
            continue;
        if (lx[x] + ly[y] != w[x][y])
            continue;
        vis[y] = true;
        if (!own[y] || dfs(own[y], lim))
        {
            own[y] = x;
            return true;
        }
    }
    return false;
}
bool check(long long lim)
{
    fill(own + 1, own + n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        fill(vis + 1, vis + n + 1, false);
        if (!dfs(i, lim))
            return false;
    }
    return true;
}
int main()
{
    cin >> n;
    long long l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            cin >> w[i][j];
        best[i] = *max_element(w[i] + 1, w[i] + n + 1);
        r = max(r, best[i] - *min_element(w[i] + 1, w[i] + n + 1));
    }
    long long ans = km(n);
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << ans << " " << l;
}
