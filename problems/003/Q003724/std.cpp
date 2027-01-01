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
vector<int> g[N];
int a[N], id[N], nxt[N], seen[N];
void visit(int s, int x)
{
    seen[x] = s;
    for (int y : g[x])
    {
        if (seen[y] == s)
            continue;
        if (id[y])
        {
            seen[y] = s;
            v[s].push_back(id[y]);
        }
        else
            visit(s, y);
    }
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
    {
        cin >> a[i];
        id[a[i]] = i;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
    }
    for (int i = 1; i <= k; ++i)
        visit(i, a[i]);
    cout << k - match(k) << "\n";
    for (int i = 1; i <= k; ++i)
    {
        if (mat[i])
            nxt[mat[i]] = i;
    }
    for (int i = 1; i <= k; ++i)
    {
        if (mat[i])
            continue;
        vector<int> p;
        for (int x = i; x; x = nxt[x])
            p.push_back(a[x]);
        cout << p.size();
        for (int y : p)
            cout << " " << y;
        cout << "\n";
    }
}
