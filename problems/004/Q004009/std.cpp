#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
struct Node
{
    int l = 0, r = 0, v = 0, pri = 0, sz = 0;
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
    tr[p].sum = tr[tr[p].l].sum + tr[tr[p].r].sum + tr[p].v;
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
bool has(int p, int x)
{
    while (p)
    {
        if (tr[p].v == x)
            return true;
        if (tr[p].v < x)
            p = tr[p].r;
        else
            p = tr[p].l;
    }
    return false;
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
        int op, v, w, x;
        scanf("%d%d", &op, &v);
        if (op == 1)
        {
            scanf("%d", &x);
            if (has(root[v], x))
                root[i] = root[v];
            else
            {
                auto [a, b] = split(root[v], x);
                root[i] = merge(merge(a, makeNode(x, pri[i])), b);
            }
        }
        else
        {
            scanf("%d%d", &w, &x);
            int a = split(root[v], x - 1).first;
            int b = split(root[w], x - 1).second;
            root[i] = merge(a, b);
        }
        auto &p = tr[root[i]];
        printf("%d %lld\n", p.sz, p.sum);
    }
}
