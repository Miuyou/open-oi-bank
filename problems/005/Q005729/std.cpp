#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, m, tot, vis[N], mat[N];
vector<int> v[N];
int bx, by;
bool dfs(int x)
{
    for (int y : v[x])
    {
        if ((x == bx && y == by) || vis[y] == tot)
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

int k, id[510][510], idx;
void read()
{
    scanf("%d%d%d", &n, &m, &k);
    while (k--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        id[x][y] = ++idx;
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

int b[N];
bool used[N];
int main()
{
    read();
    solve();
    copy(mat + 1, mat + m + 1, b + 1);
    vector<int> ans;
    for (int j = 1; j <= m; ++j)
        if (b[j])
        {
            bx = b[j];
            by = j;
            copy(b + 1, b + m + 1, mat + 1);
            mat[j] = 0;
            fill(used + 1, used + n + 1, 0);
            for (int i = 1; i <= m; ++i)
                used[mat[i]] = 1;
            bool ok = 0;
            ++tot;
            for (int i = 1; i <= n && !ok; ++i)
                if (!used[i])
                    ok = dfs(i);
            if (!ok)
                ans.push_back(id[bx][j]);
        }
    sort(ans.begin(), ans.end());
    cout << ans.size();
    for (int x : ans)
        cout << " " << x;
}
