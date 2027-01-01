#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, l[N], r[N], d[N];
long long a[N];
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (a[x] < a[y] || (a[x] == a[y] && x > y))
        swap(x, y);
    r[x] = merge(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
int pop(int x)
{
    int t = merge(l[x], r[x]);
    l[x] = r[x] = 0;
    d[x] = 1;
    return t;
}

int fa[N], sz[N], rt[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
void init()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        d[i] = sz[i] = 1;
        fa[i] = rt[i] = i;
    }
}
int join(int x, int y)
{
    if (x == y)
        return x;
    if (sz[x] < sz[y])
        swap(x, y);
    rt[x] = merge(rt[x], rt[y]);
    fa[y] = x;
    sz[x] += sz[y];
    return x;
}

bool bad[N];
int main()
{
    init();
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &y);
            join(get(x), get(y));
        }
        if (op == 3)
            bad[x] = 1;
        if (op == 2)
        {
            int &u = rt[get(x)];
            while (u && bad[u])
                u = pop(u);
            printf("%d %lld\n", u, a[u]);
            if (u)
                u = pop(u);
        }
    }
}
