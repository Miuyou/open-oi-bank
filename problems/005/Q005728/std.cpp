#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, m, tot, vis[N], mat[N];
vector<int> v[N];
bool used[N];
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (used[y] || vis[y] == tot)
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
    scanf("%d%d", &n, &k);
    m = n;
    while (k--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
}
int ans[N];
bool check(int x)
{
    fill(mat + 1, mat + n + 1, 0);
    for (int i = x + 1; i <= n; ++i)
    {
        ++tot;
        if (!dfs(i))
            return false;
    }
    return true;
}
int main()
{
    read();
    if (!check(0))
    {
        cout << -1;
        return 0;
    }
    for (int x = 1; x <= n; ++x)
    {
        sort(v[x].begin(), v[x].end());
        for (int y : v[x])
            if (!used[y])
            {
                used[y] = 1;
                if (check(x))
                {
                    ans[x] = y;
                    break;
                }
                used[y] = 0;
            }
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " ";
}
