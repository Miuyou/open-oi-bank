#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Node
{
    ll sum, best;
} t[N * 4];
void pull(int p)
{
    Node l = t[p * 2], r = t[p * 2 + 1];
    t[p] = {l.sum + r.sum, max(l.best + r.sum, r.best)};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> t[p].sum >> t[p].best;
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    pull(p);
}
void change(int p, int l, int r, int i, ll x, ll y)
{
    if (l == r)
    {
        t[p] = {x, y};
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        change(p * 2, l, m, i, x, y);
    else
        change(p * 2 + 1, m + 1, r, i, x, y);
    pull(p);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int i;
        ll x, y;
        cin >> i >> x >> y;
        change(1, 1, n, i, x, y);
        cout << max(t[1].sum, t[1].best) << "\n";
    }
}
