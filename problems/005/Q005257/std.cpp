#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ls[N], rs[N], sz[N], a[N];
unsigned key[N];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
bool rev[N];
long long s[N], w[N], b[N], d[N];
void up(int p)
{
    int x = ls[p], y = rs[p];
    sz[p] = sz[x] + sz[y] + 1;
    s[p] = s[x] + a[p] + w[p] + s[y];
}
void add(int p, long long x, long long y)
{
    if (!p)
        return;
    s[p] += (2 * x + (sz[p] - 1) * y) * sz[p] / 2;
    w[p] += x + sz[ls[p]] * y;
    b[p] += x;
    d[p] += y;
}
void turn(int p)
{
    if (!p)
        return;
    swap(ls[p], rs[p]);
    rev[p] ^= 1;
    b[p] += d[p] * (sz[p] - 1);
    d[p] = -d[p];
}
void push(int p)
{
    if (rev[p])
    {
        turn(ls[p]);
        turn(rs[p]);
        rev[p] = 0;
    }
    if (b[p] || d[p])
    {
        add(ls[p], b[p], d[p]);
        add(rs[p], b[p] + (sz[ls[p]] + 1) * d[p], d[p]);
        b[p] = d[p] = 0;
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
            cout << s[y] << '\n';
        if (t == 3)
        {
            int u, v;
            cin >> u >> v;
            add(y, u, v);
        }
        rt = merge(merge(x, y), z);
    }
}
