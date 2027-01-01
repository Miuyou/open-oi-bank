#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int l[N], r[N], d[N], root[N];
int v[N];
int who[N], f[N], sz[N], cur[N], tot;
bool before(int x, int y)
{
    if (v[x] != v[y])
        return v[x] < v[y];
    return who[x] < who[y];
}
int meld(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (before(y, x))
        swap(x, y);
    r[x] = meld(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
int find(int x)
{
    if (x == f[x])
        return x;
    return f[x] = find(f[x]);
}
void join(int x, int w)
{
    int i = ++tot;
    f[i] = root[i] = cur[x] = i;
    d[i] = sz[i] = 1;
    v[i] = w;
    who[i] = x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d", &w);
        join(i, w);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &y);
            if (!cur[x] || !cur[y])
                continue;
            int a = find(cur[x]), b = find(cur[y]);
            if (a == b)
                continue;
            if (sz[a] < sz[b])
                swap(a, b);
            f[b] = a;
            sz[a] += sz[b];
            root[a] = meld(root[a], root[b]);
        }
        if (op == 2)
        {
            if (!cur[x])
            {
                puts("0 0");
                continue;
            }
            int a = find(cur[x]), p = root[a];
            printf("%d %d\n", who[p], v[p]);
            cur[who[p]] = 0;
            root[a] = meld(l[p], r[p]);
        }
        if (op == 3)
        {
            scanf("%d", &y);
            if (!cur[x])
                join(x, y);
        }
    }
}
