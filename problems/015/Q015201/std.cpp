#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
using ll = long long;
struct Node
{
    int l, r, sz;
    unsigned int key;
    ll v, first, last, sum;
    bool rev;
};
Node a[N];
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
void pull(int p)
{
    int l = a[p].l, r = a[p].r;
    a[p].sz = a[l].sz + a[r].sz + 1;
    a[p].first = l ? a[l].first : a[p].v;
    a[p].last = r ? a[r].last : a[p].v;
    a[p].sum = a[l].sum + a[r].sum;
    if (l)
        a[p].sum += abs(a[l].last - a[p].v);
    if (r)
        a[p].sum += abs(a[p].v - a[r].first);
}
void flip(int p)
{
    if (!p)
        return;
    swap(a[p].l, a[p].r);
    swap(a[p].first, a[p].last);
    a[p].rev = !a[p].rev;
}
void push(int p)
{
    if (!a[p].rev)
        return;
    flip(a[p].l);
    flip(a[p].r);
    a[p].rev = false;
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    push(p);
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
int join(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (a[x].key > a[y].key)
    {
        push(x);
        a[x].r = join(a[x].r, y);
        pull(x);
        return x;
    }
    push(y);
    a[y].l = join(x, a[y].l);
    pull(y);
    return y;
}
int main()
{
    int n, q, root = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].v;
        a[i].first = a[i].last = a[i].v;
        a[i].key = rng();
        a[i].sz = 1;
        root = join(root, i);
    }
    while (q--)
    {
        int l, r, p, x, y, z;
        cin >> l >> r >> p;
        split(root, l - 1, x, y);
        split(y, r - l + 1, y, z);
        flip(y);
        root = join(x, z);
        split(root, p, x, z);
        root = join(join(x, y), z);
        cout << a[root].sum << "\n";
    }
}
