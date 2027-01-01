#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, m, tot, vis[N], mat[N];
vector<int> v[N];
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tot)
            continue;
        vis[y] = tot;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}

int k;
void read()
{
    scanf("%d%d%d", &n, &m, &k);
    while (k--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
}
int solve()
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tot;
        if (dfs(i))
            ++ans;
    }
    return ans;
}

bool l[N], r[N];
int p[N];
vector<int> u[N];
void leftfree(int x)
{
    l[x] = 1;
    for (int y : v[x])
        if (mat[y] && !l[mat[y]])
            leftfree(mat[y]);
}
void rightfree(int y)
{
    r[y] = 1;
    for (int x : u[y])
        if (p[x] && !r[p[x]])
            rightfree(p[x]);
}
int main()
{
    read();
    solve();
    for (int x = 1; x <= n; ++x)
        for (int y : v[x])
            u[y].push_back(x);
    for (int i = 1; i <= m; ++i)
        if (mat[i])
            p[mat[i]] = i;
    for (int i = 1; i <= n; ++i)
        if (!p[i])
            leftfree(i);
    for (int i = 1; i <= m; ++i)
        if (!mat[i])
            rightfree(i);
    for (int i = 1; i <= n; ++i)
        cout << l[i];
    cout << "\n";
    for (int i = 1; i <= m; ++i)
        cout << r[i];
}
