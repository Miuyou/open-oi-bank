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
struct Event
{
    int x, y, v;
} hist[N];
int top, ask[N], w[N];
long long sum[N];
void applyEvent(Event t)
{
    int x = find(t.x);
    if (!t.y)
    {
        sum[x] += t.v;
        hist[++top] = {x, 0, t.v};
        return;
    }
    int y = find(t.y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    sum[x] += sum[y];
    hist[++top] = {x, y, 0};
}
void undo()
{
    auto [x, y, v] = hist[top--];
    if (!y)
        sum[x] -= v;
    else
    {
        sum[x] -= sum[y];
        sz[x] -= sz[y];
        fa[y] = y;
    }
}
vector<Event> seg[N * 4];
void add(int p, int l, int r, int a, int b, Event v)
{
    if (a <= l && r <= b)
    {
        seg[p].push_back(v);
        return;
    }
    int m = (l + r) / 2;
    if (a <= m)
        add(p * 2, l, m, a, b, v);
    if (b > m)
        add(p * 2 + 1, m + 1, r, a, b, v);
}
void dfs(int p, int l, int r)
{
    int cur = top;
    for (auto t : seg[p])
        applyEvent(t);
    if (l == r)
    {
        if (ask[l])
            printf("%lld\n", sum[find(ask[l])]);
    }
    else
    {
        int m = (l + r) / 2;
        dfs(p * 2, l, m);
        dfs(p * 2 + 1, m + 1, r);
    }
    while (top > cur)
        undo();
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    init(n);
    while (m--)
    {
        int x, y, l, r;
        scanf("%d%d%d%d", &x, &y, &l, &r);
        add(1, 1, q, l, r, {x, y, 0});
    }
    for (int i = 1; i <= q; ++i)
    {
        int op, x, v;
        scanf("%d%d", &op, &x);
        if (op == 2)
            ask[i] = x;
        else
        {
            scanf("%d", &v);
            add(1, 1, q, i, q, {x, 0, v - w[x]});
            w[x] = v;
        }
    }
    dfs(1, 1, q);
}
