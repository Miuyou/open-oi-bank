#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], sz[N], pri[N], v[N];
bool rev[N];
int mn[N];
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    mn[p] = min(v[p], min(mn[l[p]], mn[r[p]]));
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
int take(int p, int &pos)
{
    push(p);
    if (mn[l[p]] == mn[p])
        l[p] = take(l[p], pos);
    else
    {
        pos += sz[l[p]] + 1;
        if (v[p] == mn[p])
            return merge(l[p], r[p]);
        r[p] = take(r[p], pos);
    }
    up(p);
    return p;
}
int main()
{
    int n, q, root = 0;
    cin >> n >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 1, 1);
    shuffle(pri + 1, pri + n + 1, rng);
    mn[0] = INT_MAX;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &v[i]);
        up(i);
        root = merge(root, i);
    }
    while (q--)
    {
        int op, a, b, x, y, z;
        scanf("%d%d%d", &op, &a, &b);
        split(root, a - 1, x, y);
        split(y, b - a + 1, y, z);
        if (op == 1)
            flip(y);
        else
        {
            int p = a - 1, w = mn[y];
            y = take(y, p);
            printf("%d %d\n", p, w);
        }
        root = merge(merge(x, y), z);
    }
}
