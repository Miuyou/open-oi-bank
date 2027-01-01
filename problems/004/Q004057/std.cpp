#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], sz[N];
int find(int x)
{
    while (fa[x] != x)
        x = fa[x];
    return x;
}
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
int m, q, st[N + 10], tot[N], hist[N], old[N], top, best = 1;
bool on[N];
void join(int id)
{
    int u = id / 2;
    int x = find(u), y = find(u + (id % 2 ? m : 1));
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    hist[++top] = y;
    old[top] = best;
    fa[y] = x;
    sz[x] += sz[y];
    best = max(best, sz[x]);
}
void undo()
{
    int y = hist[top];
    best = old[top--];
    sz[fa[y]] -= sz[y];
    fa[y] = y;
}
vector<int> seg[N * 4];
void add(int p, int l, int r, int a, int b, int v)
{
    if (a <= l && r <= b)
    {
        seg[p].push_back(v);
        return;
    }
    int mid = (l + r) / 2;
    if (a <= mid)
        add(p * 2, l, mid, a, b, v);
    if (b > mid)
        add(p * 2 + 1, mid + 1, r, a, b, v);
}
void dfs(int p, int l, int r)
{
    int cur = top;
    for (auto t : seg[p])
        join(t);
    if (l == r)
    {
        printf("%d %d\n", tot[l] - top, tot[l] ? best : 0);
    }
    else
    {
        int mid = (l + r) / 2;
        dfs(p * 2, l, mid);
        dfs(p * 2 + 1, mid + 1, r);
    }
    while (top > cur)
        undo();
}
void change(int x, int y, int id, int t)
{
    if (!on[y])
        return;
    if (on[x])
    {
        add(1, 1, q, st[id], t - 1, id);
        st[id] = 0;
    }
    else
        st[id] = t;
}
int main()
{
    int n;
    cin >> n >> m >> q;
    init(n * m);
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int u = (x - 1) * m + y;
        if (x > 1)
            change(u, u - m, 2 * (u - m) + 1, i);
        if (x < n)
            change(u, u + m, 2 * u + 1, i);
        if (y > 1)
            change(u, u - 1, 2 * (u - 1), i);
        if (y < m)
            change(u, u + 1, 2 * u, i);
        tot[i] = tot[i - 1] + (on[u] ? -1 : 1);
        on[u] = !on[u];
    }
    for (int i = 2; i <= 2 * n * m + 1; ++i)
        if (st[i])
            add(1, 1, q, st[i], q, i);
    dfs(1, 1, q);
}
