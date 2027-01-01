#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
struct Query
{
    int l, r, t, id, lb, rb;
    bool operator<(const Query &other) const
    {
        if (lb != other.lb)
            return lb < other.lb;
        if (rb != other.rb)
            return rb < other.rb;
        return t < other.t;
    }
} ask[N];
int n, a[N], cnt[N], num[N], bel[N], x[N], y[N], ans[N], width;
void add(int v)
{
    if (!cnt[v])
        ++num[bel[v]];
    ++cnt[v];
}
void del(int v)
{
    --cnt[v];
    if (!cnt[v])
        --num[bel[v]];
}
void change(int t, int l, int r)
{
    int u = x[t], v = y[t];
    if (u == v)
        return;
    bool left = l <= u && u <= r, right = l <= v && v <= r;
    if (left)
        del(a[u]);
    if (right)
        del(a[v]);
    swap(a[u], a[v]);
    if (left)
        add(a[u]);
    if (right)
        add(a[v]);
}
int mex()
{
    for (int i = 0; i <= n; i += width)
    {
        int end = min(n + 1, i + width);
        if (num[bel[i]] == end - i)
            continue;
        for (int j = i; j < end; ++j)
            if (!cnt[j])
                return j;
    }
    return n + 1;
}
int main()
{
    int q, m = 0, tot = 0;
    cin >> n >> q;
    width = sqrt(n + 1);
    int b = pow(n + q, 2.0 / 3);
    for (int i = 0; i <= n; ++i)
        bel[i] = i / width;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--)
    {
        int op, u, v;
        scanf("%d%d%d", &op, &u, &v);
        if (op == 1)
        {
            ++tot;
            x[tot] = u;
            y[tot] = v;
        }
        else
        {
            ++m;
            ask[m] = {u, v, tot, m, (u - 1) / b, (v - 1) / b};
        }
    }
    sort(ask + 1, ask + m + 1);
    int l = 1, r = 0, t = 0;
    for (int i = 1; i <= m; ++i)
    {
        auto z = ask[i];
        while (t < z.t)
            change(++t, l, r);
        while (t > z.t)
            change(t--, l, r);
        while (l > z.l)
            add(a[--l]);
        while (r < z.r)
            add(a[++r]);
        while (l < z.l)
            del(a[l++]);
        while (r > z.r)
            del(a[r--]);
        ans[z.id] = mex();
    }
    for (int i = 1; i <= m; ++i)
        printf("%d\n", ans[i]);
}
