#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 1000000007;
int to[N][2], dir[N][2], deg[N], tot;
bool vis[N];
bool add(int x, int y, int t)
{
    for (int i = 0; i < deg[x]; ++i)
        if (to[x][i] == y)
        {
            if (t && dir[x][i] == -t)
                return false;
            if (t)
                dir[x][i] = t;
            return true;
        }
    if (deg[x] == 2)
        return false;
    to[x][deg[x]] = y;
    dir[x][deg[x]++] = t;
    return true;
}
int walk(int x)
{
    if (!deg[x])
    {
        vis[x] = true;
        ++tot;
        return 1;
    }
    bool f = true, b = true;
    int pre = 0;
    while (!vis[x])
    {
        vis[x] = true;
        ++tot;
        int i = to[x][0] == pre;
        if (i >= deg[x])
            break;
        if (dir[x][i] < 0)
            f = false;
        if (dir[x][i] > 0)
            b = false;
        pre = x;
        x = to[x][i];
    }
    return f + b;
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, t;
        scanf("%d%d%d", &u, &v, &t);
        if (!add(u, v, t) || !add(v, u, -t))
        {
            cout << "0\n";
            return 0;
        }
    }
    long long ans = 1;
    int k = 0;
    for (int i = 1; i <= n; ++i)
        if (!vis[i] && deg[i] <= 1)
        {
            ans = ans * walk(i) % mod;
            ++k;
        }
    if (!k)
        ans = walk(1);
    if (tot < n)
        ans = 0;
    for (int i = 2; i < k; ++i)
        ans = ans * i % mod;
    cout << ans << "\n";
}
