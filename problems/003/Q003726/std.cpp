#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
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
vector<int> rev[N];
int a[N], b[N], to[N], cnt[N * 2];
bool l[N], r[N];
void forward_search(int x)
{
    l[x] = true;
    for (int y : v[x])
    {
        if (mat[y] && !l[mat[y]])
            forward_search(mat[y]);
    }
}
void backward_search(int y)
{
    r[y] = true;
    for (int x : rev[y])
    {
        if (to[x] && !r[to[x]])
            backward_search(to[x]);
    }
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d", &b[i]);
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        rev[y].push_back(x);
    }
    match(n);
    for (int y = 1; y <= m; ++y)
        to[mat[y]] = y;
    for (int i = 1; i <= n; ++i)
    {
        if (!to[i])
            forward_search(i);
    }
    for (int j = 1; j <= m; ++j)
    {
        if (!mat[j])
            backward_search(j);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (l[i])
            cnt[a[i]]++;
    }
    long long ans = 0;
    for (int j = 1; j <= m; ++j)
    {
        if (r[j])
            ans += cnt[b[j]];
    }
    cout << ans;
}
