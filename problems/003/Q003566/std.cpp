#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], sz[N], pri[N], v[N];
bool rev[N];
int a[N], b[N], cnt;
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
}
void flip(int p)
{
    if (!p)
        return;
    swap(l[p], r[p]);
    rev[p] = !rev[p];
}
void push(int p)
{
    if (rev[p])
    {
        flip(l[p]);
        flip(r[p]);
        rev[p] = 0;
    }
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    push(p);
    if (k <= sz[l[p]])
    {
        y = p;
        split(l[p], k, x, l[p]);
    }
    else
    {
        x = p;
        split(r[p], k - sz[l[p]] - 1, r[p], y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        push(x);
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    push(y);
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
void print(int p)
{
    if (!p)
        return;
    push(p);
    print(l[p]);
    if (cnt++)
        putchar(' ');
    printf("%d", v[p]);
    print(r[p]);
}
int main()
{
    int n, q, root = 0;
    cin >> n >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 1, 1);
    shuffle(pri + 1, pri + n + 1, rng);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &v[i]);
        sz[i] = 1;
        root = merge(root, i);
    }
    for (int i = 1; i <= q; ++i)
        scanf("%d%d", &a[i], &b[i]);
    for (int i = q; i >= 1; --i)
    {
        int x, y, z;
        split(root, b[i] - a[i] + 1, y, z);
        split(z, a[i] - 1, x, z);
        flip(y);
        root = merge(merge(x, y), z);
    }
    print(root);
}
