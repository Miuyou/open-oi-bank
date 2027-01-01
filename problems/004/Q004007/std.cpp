#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
struct Node
{
    int l = 0, r = 0, v = 0, pri = 0, sz = 0;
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
    if (!p)
        return {0, 0};
    p = copyNode(p);
    if (tr[p].v <= k)
    {
        auto [x, y] = split(tr[p].r, k);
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
pair<int, int> nearPoint(int p, int x)
{
    int l = 0, r = 0;
    while (p)
    {
        if (tr[p].v == x)
            return {x, x};
        if (tr[p].v < x)
        {
            l = tr[p].v;
            p = tr[p].r;
        }
        else
        {
            r = tr[p].v;
            p = tr[p].l;
        }
    }
    return {l, r};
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
        if (op == 1)
        {
            auto [u, c] = split(root[v], x);
            auto [a, b] = split(u, x - 1);
            if (b)
                b = 0;
            else
                b = makeNode(x, pri[i]);
            root[i] = merge(merge(a, b), c);
        }
        else
        {
            auto [l, r] = nearPoint(root[v], x);
            printf("%d %d\n", l, r);
            root[i] = root[v];
        }
    }
}
