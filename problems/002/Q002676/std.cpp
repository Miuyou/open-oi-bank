#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int root, f[N], c[N][2], sz[N], s[N];
bool tag[N];
int build(int l, int r, int p)
{
    if (l > r)
        return 0;
    int x = (l + r) / 2;
    f[x] = p;
    sz[x] = r - l + 1;
    c[x][0] = build(l, x - 1, x);
    c[x][1] = build(x + 1, r, x);
    return x;
}
void up(int x)
{
    sz[x] = sz[c[x][0]] + sz[c[x][1]] + 1;
}
void flip(int x)
{
    if (!x)
        return;
    tag[x] ^= 1;
    swap(c[x][0], c[x][1]);
}
void down(int x)
{
    if (!tag[x])
        return;
    flip(c[x][0]);
    flip(c[x][1]);
    tag[x] = 0;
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
    int top = 0;
    for (int i = x; i; i = f[i])
        s[++top] = i;
    while (top)
        down(s[top--]);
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
        down(x);
        int t = sz[c[x][0]] + 1;
        if (t == k)
            return x;
        if (k < t)
            x = c[x][0];
        else
        {
            k -= t;
            x = c[x][1];
        }
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    root = build(1, n + 2, 0);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &y);
            int u = kth(x);
            splay(u, 0);
            int v = kth(y + 2);
            splay(v, u);
            flip(c[v][0]);
        }
        else if (op == 2)
        {
            splay(x + 1, 0);
            printf("%d\n", sz[c[root][0]]);
        }
        else
        {
            int u = kth(x + 1);
            splay(u, 0);
            printf("%d\n", u - 1);
        }
    }
}
