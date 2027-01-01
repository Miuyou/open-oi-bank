#include <bits/stdc++.h>
using namespace std;
const int N = 510;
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
const int K = 4000 + 10;
const int Q = 100000 + 10;
int x[K], y[K], cnt[K], d[Q], ans[Q];
bool used[N];
bool extend(int n, int m)
{
    memset(used, 0, sizeof used);
    for (int j = 1; j <= m; ++j)
        used[mat[j]] = true;
    ++tim;
    for (int i = 1; i <= n; ++i)
    {
        if (!used[i] && dfs(i))
            return true;
    }
    return false;
}
int main()
{
    int n, m, k, q;
    cin >> n >> m >> k >> q;
    for (int i = 1; i <= k; ++i)
        cin >> x[i] >> y[i];
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &d[i]);
        ++cnt[d[i]];
    }
    for (int i = 1; i <= k; ++i)
    {
        if (!cnt[i])
            v[x[i]].push_back(y[i]);
    }
    int cur = match(n);
    for (int i = q; i >= 1; --i)
    {
        ans[i] = cur;
        int j = d[i];
        if (--cnt[j])
            continue;
        v[x[j]].push_back(y[j]);
        if (extend(n, m))
            cur++;
    }
    for (int i = 1; i <= q; ++i)
        printf("%d ", ans[i]);
}
