#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Tag
{
    ll s, v, c;
};
struct Node
{
    ll a, b;
    Tag tag;
};
Node tr[N * 4];
void pull(int p)
{
    tr[p].a = tr[p * 2].a + tr[p * 2 + 1].a;
    tr[p].b = tr[p * 2].b + tr[p * 2 + 1].b;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> tr[p].a;
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    pull(p);
}
void applytag(int p, int len, Tag t)
{
    Node &x = tr[p];
    x.b += t.s * x.a + len * t.c;
    x.a = len * t.v;
    Tag &u = x.tag;
    if (!u.s)
        u = t;
    else
    {
        u.c += t.s * u.v + t.c;
        u.v = t.v;
    }
}
void push(int p, int l, int r)
{
    if (!tr[p].tag.s)
        return;
    int m = (l + r) / 2;
    applytag(p * 2, m - l + 1, tr[p].tag);
    applytag(p * 2 + 1, r - m, tr[p].tag);
    tr[p].tag = {0, 0, 0};
}
void change(int p, int l, int r, int x, int y, Tag t)
{
    if (x <= l && r <= y)
    {
        applytag(p, r - l + 1, t);
        return;
    }
    push(p, l, r);
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x, y, t);
    if (y > m)
        change(p * 2 + 1, m + 1, r, x, y, t);
    pull(p);
}
ll query(int p, int l, int r, int x, int y, int t)
{
    if (x <= l && r <= y)
        return tr[p].a * t + tr[p].b;
    push(p, l, r);
    int m = (l + r) / 2;
    ll ans = 0;
    if (x <= m)
        ans += query(p * 2, l, m, x, y, t);
    if (y > m)
        ans += query(p * 2 + 1, m + 1, r, x, y, t);
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    for (int i = 1; i <= q; ++i)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            ll x;
            cin >> x;
            change(1, 1, n, l, r, {i, x, -i * x});
        }
        else
            cout << query(1, 1, n, l, r, i) << "\n";
    }
}
