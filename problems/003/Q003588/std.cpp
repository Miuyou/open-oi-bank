#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct node
{
    int l, r, d, id;
} t[N * 33];
int root[N], a[N], tot;
int meld(int x, int y)
{
    if (!x || !y)
        return x + y;
    int u = t[x].id, v = t[y].id;
    if (a[u] > a[v] || (a[u] == a[v] && u > v))
        swap(x, y);
    int p = ++tot;
    t[p] = t[x];
    t[p].r = meld(t[x].r, y);
    if (t[t[p].l].d < t[t[p].r].d)
        swap(t[p].l, t[p].r);
    t[p].d = t[t[p].r].d + 1;
    return p;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v;
        scanf("%d%d", &op, &v);
        int p = root[v];
        if (op == 1)
        {
            scanf("%d", &a[i]);
            t[++tot] = {0, 0, 1, i};
            root[i] = meld(p, tot);
        }
        else
        {
            int u = t[p].id;
            printf("%d %d\n", u, a[u]);
            root[i] = meld(t[p].l, t[p].r);
        }
    }
}
