#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
pair<int, int> a[N];
int l[N], r[N], st[N], sz[N], h[N], g[N];
long long cnt;
void dfs(int u)
{
    if (!u)
        return;
    int x = l[u], y = r[u];
    dfs(x);
    dfs(y);
    sz[u] = sz[x] + sz[y] + 1;
    cnt += sz[u] - 1;
    h[u] = max(h[x], h[y]) + 1;
    if (sz[x] > sz[y])
        swap(x, y);
    g[u] = max(g[x] + 1, g[y]);
}
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i].second;
        while (t && st[t] > x)
            l[x] = st[t--];
        if (t)
            r[st[t]] = x;
        st[++t] = x;
    }
    dfs(st[1]);
    cout << cnt << " " << h[st[1]] << " " << g[st[1]];
}
