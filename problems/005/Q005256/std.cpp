#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ls[N], rs[N], sz[N], a[N];
unsigned key[N];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
bool rev[N];
long long s[N], lft[N], rgt[N], mx[N];
int d[N];
bool setv[N];
void up(int p)
{
    int x = ls[p], y = rs[p];
    sz[p] = sz[x] + sz[y] + 1;
    s[p] = s[x] + a[p] + s[y];
    lft[p] = s[x] + a[p] + max(0LL, lft[y]);
    rgt[p] = s[y] + a[p] + max(0LL, rgt[x]);
    mx[p] = a[p] + max(0LL, rgt[x]) + max(0LL, lft[y]);
    if (x)
    {
        lft[p] = max(lft[p], lft[x]);
        mx[p] = max(mx[p], mx[x]);
    }
    if (y)
    {
        rgt[p] = max(rgt[p], rgt[y]);
        mx[p] = max(mx[p], mx[y]);
    }
}
void cover(int p, int v)
{
    if (!p)
        return;
    setv[p] = 1;
    d[p] = a[p] = v;
    s[p] = 1LL * sz[p] * v;
    lft[p] = rgt[p] = mx[p] = max(s[p], 1LL * v);
}
void turn(int p)
{
    if (!p)
        return;
    swap(ls[p], rs[p]);
    rev[p] ^= 1;
    swap(lft[p], rgt[p]);
}
void push(int p)
{
    if (rev[p])
    {
        turn(ls[p]);
        turn(rs[p]);
        rev[p] = 0;
    }
    if (setv[p])
    {
        cover(ls[p], d[p]);
        cover(rs[p], d[p]);
        setv[p] = 0;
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
    if (sz[ls[p]] >= k)
    {
        y = p;
        split(ls[p], k, x, ls[p]);
    }
    else
    {
        x = p;
        split(rs[p], k - sz[ls[p]] - 1, rs[p], y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (key[x] < key[y])
    {
        push(x);
        rs[x] = merge(rs[x], y);
        up(x);
        return x;
    }
    push(y);
    ls[y] = merge(x, ls[y]);
    up(y);
    return y;
}

int main()
{
    int n, q, rt = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        key[i] = rnd();
        up(i);
        rt = merge(rt, i);
    }
    while (q--)
    {
        int t, l, r, x, y, z;
        cin >> t >> l >> r;
        split(rt, r, x, z);
        split(x, l - 1, x, y);
        if (t == 1)
            turn(y);
        if (t == 2)
            cout << mx[y] << '\n';
        if (t == 3)
        {
            int w;
            cin >> w;
            cover(y, w);
        }
        rt = merge(merge(x, y), z);
    }
}
