#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
int fa[N], sz[N];
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
int find(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = find(fa[x]);
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
char a[N][N];
int deg[N], l[N], r[N];
vector<int> v[N], order;
queue<int> q;
int main()
{
    int n, m;
    cin >> n >> m;
    init(n + m);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] == '=')
                merge(i, n + j);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] == '=' || a[i][j] == '?')
                continue;
            int x = find(i), y = find(n + j);
            if (a[i][j] == '>')
                swap(x, y);
            v[x].push_back(y);
            deg[y]++;
        }
    }
    int count_root = 0, h = 1;
    for (int i = 1; i <= n + m; ++i)
    {
        if (find(i) != i)
            continue;
        count_root++;
        l[i] = r[i] = 1;
        if (!deg[i])
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        order.push_back(x);
        h = max(h, l[x]);
        for (int y : v[x])
        {
            l[y] = max(l[y], l[x] + 1);
            if (--deg[y] == 0)
                q.push(y);
        }
    }
    if ((int)order.size() != count_root)
    {
        cout << -1;
        return 0;
    }
    reverse(order.begin(), order.end());
    int ans = 0;
    for (int x : order)
    {
        for (int y : v[x])
            r[x] = max(r[x], r[y] + 1);
        if (l[x] + r[x] - 1 == h)
            ans += sz[x];
    }
    cout << h << " " << ans;
}
