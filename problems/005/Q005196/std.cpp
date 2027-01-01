#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], ch[N][2], fa[N], sz[N], root;
long long sum[N];
void up(int x)
{
    int l = ch[x][0], r = ch[x][1];
    sz[x] = sz[l] + sz[r] + 1;
    sum[x] = sum[l] + sum[r] + a[x];
}
int build(int l, int r, int f)
{
    if (l > r)
        return 0;
    int x = (l + r) / 2;
    fa[x] = f;
    ch[x][0] = build(l, x - 1, x);
    ch[x][1] = build(x + 1, r, x);
    up(x);
    return x;
}
int dir(int x)
{
    return ch[fa[x]][1] == x;
}
void rotate(int x)
{
    int y = fa[x], z = fa[y], d = dir(x), b = ch[x][d ^ 1];
    if (z)
        ch[z][dir(y)] = x;
    fa[x] = z;
    ch[y][d] = b;
    if (b)
        fa[b] = y;
    ch[x][d ^ 1] = y;
    fa[y] = x;
    up(y);
    up(x);
}
void splay(int x, int f)
{
    while (fa[x] != f)
    {
        int y = fa[x];
        if (fa[y] != f)
            rotate(dir(x) == dir(y) ? y : x);
        rotate(x);
    }
    if (!f)
        root = x;
}
int kth(int k)
{
    int x = root;
    while (true)
    {
        int t = sz[ch[x][0]] + 1;
        if (k == t)
            return x;
        if (k < t)
            x = ch[x][0];
        else
        {
            k -= t;
            x = ch[x][1];
        }
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n + 1; ++i)
        cin >> a[i];
    root = build(1, n + 2, 0);
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        splay(kth(l), 0);
        int y = kth(r + 2);
        splay(y, root);
        int t = ch[y][0];
        printf("%lld\n", sum[t]);
        ch[y][0] = 0;
        fa[t] = 0;
        up(y);
        up(root);
        splay(kth(sz[root] - 1), 0);
        y = kth(sz[root]);
        splay(y, root);
        ch[y][0] = t;
        fa[t] = y;
        up(y);
        up(root);
    }
}
