#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 1000000007;
vector<pair<int, int>> e[N * 4];
vector<int> history;
int f[N], sz[N], pw[N], cnt, odd;
int find(int x)
{
    while (x != f[x])
        x = f[x];
    return x;
}
void merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (sz[x] > sz[y])
        swap(x, y);
    odd -= sz[x] % 2 + sz[y] % 2;
    history.push_back(x);
    f[x] = y;
    sz[y] += sz[x];
    odd += sz[y] % 2;
    --cnt;
}
void undo()
{
    int x = history.back(), y = f[x];
    history.pop_back();
    odd -= sz[y] % 2;
    f[x] = x;
    sz[y] -= sz[x];
    odd += sz[x] % 2 + sz[y] % 2;
    ++cnt;
}
void insert(int p, int l, int r, int x, int y, int u, int v)
{
    if (x <= l && r <= y)
    {
        e[p].push_back({u, v});
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        insert(p * 2, l, mid, x, y, u, v);
    if (y > mid)
        insert(p * 2 + 1, mid + 1, r, x, y, u, v);
}
void solve(int p, int l, int r)
{
    int k = history.size();
    for (auto [u, v] : e[p])
        merge(u, v);
    if (l == r)
        cout << (odd ? pw[cnt - 1] : 0) << "\n";
    else
    {
        int mid = (l + r) / 2;
        solve(p * 2, l, mid);
        solve(p * 2 + 1, mid + 1, r);
    }
    while (int(history.size()) > k)
        undo();
}
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    odd = cnt = n;
    pw[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
        pw[i] = 2 * pw[i - 1] % mod;
    }
    while (m--)
    {
        int u, v, l, r;
        cin >> u >> v >> l >> r;
        insert(1, 1, t, l, r, u, v);
    }
    solve(1, 1, t);
}
