#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], sz[N], pri[N], v[N];
bool rev[N];
struct info
{
    int n, a, b, pre, suf;
} t[N];
info join(info x, info y)
{
    if (!x.n || !y.n)
        return x.n ? x : y;
    int a = x.pre, b = y.suf;
    if (x.pre == x.n && x.b <= y.a)
        a += y.pre;
    if (y.suf == y.n && x.b >= y.a)
        b += x.suf;
    return {x.n + y.n, x.a, y.b, a, b};
}
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    info u = {1, v[p], v[p], 1, 1};
    t[p] = join(join(t[l[p]], u), t[r[p]]);
}
void flip(int p)
{
    if (!p)
        return;
    swap(l[p], r[p]);
    rev[p] = !rev[p];
    swap(t[p].a, t[p].b);
    swap(t[p].pre, t[p].suf);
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
int countbig(int p, int x)
{
    if (!p)
        return 0;
    push(p);
    if (v[p] <= x)
        return countbig(l[p], x);
    return sz[l[p]] + 1 + countbig(r[p], x);
}
int change(int p, int start)
{
    int k = sz[p] - t[p].suf;
    if (!k)
    {
        if (t[p].a == t[p].b)
            puts("0 0");
        else
            printf("%d %d\n", start, t[p].b);
        flip(p);
        return p;
    }
    int a, b, c, d, x, y;
    split(p, k, a, b);
    split(a, k - 1, a, x);
    int j = countbig(b, v[x]);
    split(b, j - 1, c, d);
    split(d, 1, y, d);
    printf("%d %d\n", start + k - 1, v[y]);
    b = merge(merge(c, x), d);
    flip(b);
    return merge(merge(a, y), b);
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
        up(i);
        root = merge(root, i);
    }
    while (q--)
    {
        int a, b, x, y, z;
        scanf("%d%d", &a, &b);
        split(root, a - 1, x, y);
        split(y, b - a + 1, y, z);
        y = change(y, a);
        root = merge(merge(x, y), z);
    }
}
