#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
int ls[N], rs[N], sz[N], a[N], L[N], R[N];
unsigned key[N];
long long f[N], g[N];
bool rev[N];
void up(int p)
{
    int x = ls[p], y = rs[p];
    sz[p] = sz[x] + sz[y] + 1;
    L[p] = x ? L[x] : a[p];
    R[p] = y ? R[y] : a[p];
    f[p] = f[x] + f[y];
    if (x)
        f[p] += max(0, a[p] - R[x]);
    if (y)
        f[p] += max(0, L[y] - a[p]);
    g[p] = f[p] + L[p] - R[p];
}
void turn(int p)
{
    if (!p)
        return;
    swap(ls[p], rs[p]);
    swap(L[p], R[p]);
    swap(f[p], g[p]);
    rev[p] ^= 1;
}
void push(int p)
{
    if (!rev[p])
        return;
    turn(ls[p]);
    turn(rs[p]);
    rev[p] = 0;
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
        else
            cout << f[y] << '\n';
        rt = merge(merge(x, y), z);
    }
}
