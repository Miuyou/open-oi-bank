#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int f[N], sz[N];
long long d[N], ans;
vector<pair<int, int>> e[4 * N], st;
int find(int x)
{
    while (f[x] != x)
        x = f[x];
    return x;
}
long long cost(int x)
{
    return max(0LL, d[x]);
}
void merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    st.push_back({x, y});
    ans -= cost(x) + cost(y);
    f[y] = x;
    d[x] += d[y];
    sz[x] += sz[y];
    ans += cost(x);
}
void undo()
{
    auto [x, y] = st.back();
    st.pop_back();
    ans -= cost(x);
    f[y] = y;
    d[x] -= d[y];
    sz[x] -= sz[y];
    ans += cost(x) + cost(y);
}
void add(int p, int l, int r, int a, int b, int x, int y)
{
    if (a <= l && r <= b)
    {
        e[p].push_back({x, y});
        return;
    }
    int mid = (l + r) / 2;
    if (a <= mid)
        add(p * 2, l, mid, a, b, x, y);
    if (b > mid)
        add(p * 2 + 1, mid + 1, r, a, b, x, y);
}
void dfs(int p, int l, int r)
{
    int h = st.size();
    for (auto [u, v] : e[p])
        merge(u, v);
    if (l == r)
        cout << ans << "\n";
    else
    {
        int mid = (l + r) / 2;
        dfs(p * 2, l, mid);
        dfs(p * 2 + 1, mid + 1, r);
    }
    while ((int)st.size() > h)
        undo();
}
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        d[i] = b - a;
        f[i] = i;
        sz[i] = 1;
        ans += cost(i);
    }
    for (int i = 1; i <= m; ++i)
    {
        int u, v, l, r;
        cin >> u >> v >> l >> r;
        add(1, 1, t, l, r, u, v);
    }
    dfs(1, 1, t);
}
