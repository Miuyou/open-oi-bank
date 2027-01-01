#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ls[N], rs[N], sz[N], a[N], tot;
unsigned key[N];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
void up(int p)
{
    sz[p] = sz[ls[p]] + 1 + sz[rs[p]];
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    if (a[p] <= k)
    {
        x = p;
        split(rs[p], k, rs[p], y);
    }
    else
    {
        y = p;
        split(ls[p], k, x, ls[p]);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (key[x] < key[y])
    {
        rs[x] = merge(rs[x], y);
        up(x);
        return x;
    }
    ls[y] = merge(x, ls[y]);
    up(y);
    return y;
}
int kth(int p, int k)
{
    if (!p)
        return 0;
    if (k <= sz[ls[p]])
        return kth(ls[p], k);
    if (k == sz[ls[p]] + 1)
        return a[p];
    return kth(rs[p], k - sz[ls[p]] - 1);
}
int main()
{
    int q, rt = 0, ans = 0;
    cin >> q;
    while (q--)
    {
        int t, x, l, r;
        cin >> t >> x;
        x ^= ans;
        if (t == 4)
            ans = kth(rt, x + 1);
        else
        {
            split(rt, x - (t == 2), l, r);
            if (t == 1)
            {
                a[++tot] = x;
                key[tot] = rnd();
                sz[tot] = 1;
                l = merge(l, tot);
            }
            if (t == 2)
                l = 0;
            if (t == 3)
                ans = sz[l];
            rt = merge(l, r);
        }
        if (t >= 3)
            cout << ans << '\n';
    }
}
