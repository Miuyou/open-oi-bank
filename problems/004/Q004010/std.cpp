#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
struct Node
{
    int l = 0, r = 0, v = 0, pri = 0, sz = 0;
    long long sum = 0, mn = 0;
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
    tr[p].sum = l.sum + tr[p].v + r.sum;
    tr[p].mn = min(l.mn, l.sum + tr[p].v + r.mn);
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
int main()
{
    int q;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x, y;
        scanf("%d%d%d%d", &op, &v, &x, &y);
        if (op == 1)
        {
            auto [a, b] = split(root[v], x);
            root[i] = merge(merge(a, makeNode(y, pri[i])), b);
        }
        else
        {
            auto [a, b] = split(root[v], x - 1);
            int c = split(b, y - x + 1).second;
            root[i] = merge(a, c);
        }
        printf("%lld\n", -tr[root[i]].mn);
    }
}
