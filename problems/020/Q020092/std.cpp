#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Axis
{
    int id;
    ll pos, step, len;
    ll at(ll i) const
    {
        return pos + (i - 1) * step;
    }
    void flip()
    {
        pos = at(len);
        step = -step;
    }
    void cut(ll i, ll k)
    {
        pos = at(i);
        len = k;
    }
    void sample()
    {
        if (len == 1)
            return;
        len = (len + 1) / 2;
        step *= 2;
    }
};
struct Window
{
    Axis row, col;
    void rotate_right()
    {
        swap(row, col);
        col.flip();
    }
    void crop(ll i, ll j, ll h, ll w)
    {
        row.cut(i, h);
        col.cut(j, w);
    }
    Axis axis(int id) const
    {
        return row.id == id ? row : col;
    }
};
ll common(Axis a, Axis b)
{
    if (abs(a.step) < abs(b.step))
        swap(a, b);
    ll u = min(a.pos, a.at(a.len)), v = min(b.pos, b.at(b.len));
    ll l = max(u, v);
    ll r = min(max(a.pos, a.at(a.len)), max(b.pos, b.at(b.len)));
    ll d = abs(a.step);
    if (l > r || (u - v) % abs(b.step) != 0)
        return 0;
    ll x = u + (l - u + d - 1) / d * d;
    if (x > r)
        return 0;
    return (r - x) / d + 1;
}
int main()
{
    int h, w, n, q;
    cin >> h >> w >> n >> q;
    Window start = {{0, 1, 1, h}, {1, 1, 1, w}};
    vector<Window> a(n + 1, start);
    while (q--)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'R')
            a[x].rotate_right();
        else if (op == 'M')
            a[x].col.flip();
        else if (op == 'D')
            a[x].row.sample();
        else if (op == 'C')
        {
            int i, j, u, v;
            cin >> i >> j >> u >> v;
            a[x].crop(i, j, u, v);
        }
        else
        {
            int y;
            cin >> y;
            ll u = common(a[x].axis(0), a[y].axis(0));
            ll v = common(a[x].axis(1), a[y].axis(1));
            cout << u * v << "\n";
        }
    }
}
