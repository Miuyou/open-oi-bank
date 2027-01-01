#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
struct Node
{
    int l = 0, r = 0, v = 0, pri = 0, sz = 0;
    int mn = 0, mx = 0, diff = 0;
    long long sum = 0;
};
deque<Node> tr(1);
int root[N], pri[N];
int copyNode(int p)
{
    tr.push_back(tr[p]);
    return tr.size() - 1;
}
void up(int p)
{
    tr[p].sz = tr[tr[p].l].sz + tr[tr[p].r].sz + 1;
    auto &l = tr[tr[p].l];
    auto &r = tr[tr[p].r];
    int x = tr[p].v;
    tr[p].sum = l.sum + r.sum + x;
    tr[p].mn = l.sz ? l.mn : x;
    tr[p].mx = r.sz ? r.mx : x;
    tr[p].diff = l.diff + r.diff + 1;
    if (l.sz && l.mx == x)
        --tr[p].diff;
    if (r.sz && r.mn == x)
        --tr[p].diff;
}
int makeNode(int v, int k)
{
    int p = copyNode(0);
    tr[p].v = v;
    tr[p].pri = k;
    up(p);
    return p;
}
pair<int, int> split(int p, int k)
{
    if (k <= 0)
        return {0, p};
    if (k >= tr[p].sz)
        return {p, 0};
    p = copyNode(p);
    int c = tr[tr[p].l].sz;
    if (c < k)
    {
        auto [x, y] = split(tr[p].r, k - c - 1);
        tr[p].r = x;
        up(p);
        return {p, y};
    }
    auto [x, y] = split(tr[p].l, k);
    tr[p].l = y;
    up(p);
    return {x, p};
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (tr[x].pri < tr[y].pri)
    {
        x = copyNode(x);
        tr[x].r = merge(tr[x].r, y);
        up(x);
        return x;
    }
    y = copyNode(y);
    tr[y].l = merge(x, tr[y].l);
    up(y);
    return y;
}
int countPre(int p, int v)
{
    int s = 0;
    while (p)
    {
        if (tr[p].v <= v)
        {
            s += tr[tr[p].l].sz + 1;
            p = tr[p].r;
        }
        else
            p = tr[p].l;
    }
    return s;
}
int main()
{
    int q;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x;
        scanf("%d%d%d", &op, &v, &x);
        int p = root[v];
        if (op == 1)
        {
            auto [a, b] = split(p, countPre(p, x));
            root[i] = merge(merge(a, makeNode(x, pri[i])), b);
        }
        else
        {
            int y;
            scanf("%d", &y);
            auto [a, t] = split(p, x - 1);
            auto [b, c] = split(t, y - x + 1);
            printf("%d %lld\n", tr[b].diff, tr[b].sum);
            root[i] = merge(a, c);
        }
    }
}
