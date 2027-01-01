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
int a[N], w[N];
bool cmp(int x, int y)
{
    return w[x] > w[y];
}
int main()
{
    int n, m, k, s;
    cin >> n >> m >> k >> s;
    for (int i = 1; i <= n; ++i)
    {
        a[i] = i;
        cin >> w[i];
    }
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    sort(a + 1, a + n + 1, cmp);
    long long ans = 0;
    for (int i = 1; i <= n && s; ++i)
    {
        ++tim;
        if (dfs(a[i]))
        {
            ans += w[a[i]];
            --s;
        }
    }
    if (s)
        cout << "NO";
    else
        cout << ans;
}
