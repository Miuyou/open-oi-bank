#include <bits/stdc++.h>
using namespace std;
const int N = 310;
vector<int> v[N];
int mat[N], vis[N], tim;
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tim)
            continue;
        vis[y] = tim;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}
int match(int n)
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tim;
        if (dfs(i))
            ++ans;
    }
    return ans;
}
struct Cell
{
    int x, y;
};
map<int, vector<Cell>> pos;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            scanf("%d", &x);
            pos[x].push_back({i, j});
        }
    }
    int ans = n * m;
    for (auto &p : pos)
    {
        for (int i = 1; i <= n; ++i)
            v[i].clear();
        fill(mat + 1, mat + m + 1, 0);
        for (auto [i, j] : p.second)
            v[i].push_back(j);
        ans -= match(n);
    }
    cout << ans;
}
