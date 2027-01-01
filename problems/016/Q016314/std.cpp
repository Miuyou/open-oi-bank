#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N], a[N], b[N];
struct node
{
    int x[2], y[2];
} t[N * 4];
bool better(int x, int y, int w[])
{
    return x && (!y || w[x] > w[y] || (w[x] == w[y] && x < y));
}
void add(int p[], int x, int w[])
{
    if (!x)
        return;
    if (better(x, p[0], w))
    {
        if (c[x] != c[p[0]])
            p[1] = p[0];
        p[0] = x;
    }
    else if (c[x] != c[p[0]] && better(x, p[1], w))
        p[1] = x;
}
node join(node p, node s)
{
    for (int i = 0; i < 2; ++i)
    {
        add(p.x, s.x[i], a);
        add(p.y, s.y[i], b);
    }
    return p;
}
void update(int p, int l, int r, int x)
{
    if (l == r)
    {
        t[p] = {{l, 0}, {l, 0}};
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        update(p * 2, l, mid, x);
    else
        update(p * 2 + 1, mid + 1, r, x);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = {{l, 0}, {l, 0}};
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return join(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> a[i] >> b[i];
    build(1, 1, n);
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i;
            cin >> i;
            cin >> c[i] >> a[i] >> b[i];
            update(1, 1, n, i);
        }
        else
        {
            int l, r;
            cin >> l >> r;
            node z = query(1, 1, n, l, r);
            int u = 0, v = 0;
            for (int x : z.x)
            {
                for (int y : z.y)
                {
                    if (!x || !y || c[x] == c[y])
                        continue;
                    int s = a[x] + b[y], h = a[u] + b[v];
                    if (!u || s > h || (s == h && make_pair(x, y) < make_pair(u, v)))
                    {
                        u = x;
                        v = y;
                    }
                }
            }
            cout << u << " " << v << "\n";
        }
    }
}
