#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int root, f[N], c[N][2], sz[N], a[N];
long long s[N];
void up(int x)
{
    sz[x] = sz[c[x][0]] + sz[c[x][1]] + 1;
    s[x] = s[c[x][0]] + s[c[x][1]] + a[x];
}
int build(int l, int r, int p)
{
    if (l > r)
        return 0;
    int x = (l + r) / 2;
    f[x] = p;
    c[x][0] = build(l, x - 1, x);
    c[x][1] = build(x + 1, r, x);
    up(x);
    return x;
}
void rotate(int x)
{
    int y = f[x], z = f[y], d = c[y][1] == x, t = c[x][d ^ 1];
    if (z)
        c[z][c[z][1] == y] = x;
    f[x] = z;
    c[y][d] = t;
    if (t)
        f[t] = y;
    c[x][d ^ 1] = y;
    f[y] = x;
    up(y);
    up(x);
}
void splay(int x, int p)
{
    while (f[x] != p)
    {
        int y = f[x], z = f[y];
        if (z != p)
        {
            if ((c[y][1] == x) == (c[z][1] == y))
                rotate(y);
            else
                rotate(x);
        }
        rotate(x);
    }
    if (!p)
        root = x;
}
int kth(int k)
{
    int x = root;
    while (1)
    {
        int v = sz[c[x][0]] + 1;
        if (k == v)
            return x;
        if (k < v)
            x = c[x][0];
        else
        {
            k -= v;
            x = c[x][1];
        }
    }
}
int cut(int l, int r)
{
    int x = kth(l);
    splay(x, 0);
    int y = kth(r + 2);
    splay(y, x);
    return y;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n + 1; ++i)
        scanf("%d", &a[i]);
    int tot = n + 2;
    root = build(1, tot, 0);
    while (q--)
    {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            int p = cut(l + 1, l);
            a[++tot] = r;
            up(tot);
            f[tot] = p;
            c[p][0] = tot;
            up(p);
            up(root);
        }
        else
        {
            int p = cut(l, r), t = c[p][0];
            printf("%lld\n", s[t]);
            if (op == 2)
            {
                c[p][0] = f[t] = 0;
                up(p);
                up(root);
            }
        }
    }
}
