#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
using ll = long long;
struct Node
{
    int l, r, sz;
    unsigned int key;
    ll x, sum, mn;
};
Node a[N];
int tot;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
void pull(int p)
{
    int l = a[p].l, r = a[p].r;
    a[p].sz = a[l].sz + 1 + a[r].sz;
    a[p].sum = a[l].sum + a[p].x + a[r].sum;
    a[p].mn = min(a[l].mn, a[l].sum + a[p].x + a[r].mn);
}
int make(ll x)
{
    int p = ++tot;
    a[p].x = x;
    a[p].key = rng();
    pull(p);
    return p;
}
int join(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (a[x].key > a[y].key)
    {
        a[x].r = join(a[x].r, y);
        pull(x);
        return x;
    }
    a[y].l = join(x, a[y].l);
    pull(y);
    return y;
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    int s = a[a[p].l].sz;
    if (k <= s)
    {
        y = p;
        split(a[p].l, k, x, a[p].l);
    }
    else
    {
        x = p;
        split(a[p].r, k - s - 1, a[p].r, y);
    }
    pull(p);
}
int firstbad(int p, ll k)
{
    if (k + a[p].mn >= 0)
        return 0;
    int skip = 0;
    while (p)
    {
        int l = a[p].l;
        if (k + a[l].mn < 0)
        {
            p = l;
            continue;
        }
        skip += a[l].sz + 1;
        k += a[l].sum + a[p].x;
        if (k < 0)
            return skip;
        p = a[p].r;
    }
    return 0;
}
int main()
{
    int n, q, root = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        ll x;
        cin >> x;
        root = join(root, make(x));
    }
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'Q')
        {
            ll k;
            cin >> k;
            cout << firstbad(root, k) << "\n";
        }
        else
        {
            int p, l, r;
            cin >> p;
            if (op == 'I')
            {
                ll x;
                cin >> x;
                split(root, p, l, r);
                root = join(join(l, make(x)), r);
            }
            else
            {
                int t;
                split(root, p - 1, l, r);
                split(r, 1, t, r);
                root = join(l, r);
            }
        }
    }
}
