#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, V = 200000;
const ll inf = 1LL << 60;
int tr[2][V * 4];
ll k[N], b[N];
ll value(int i, int x)
{
    return k[i] * x + b[i];
}
void add(int c, int p, int l, int r, int i)
{
    int &j = tr[c][p];
    if (!j)
    {
        j = i;
        return;
    }
    int m = (l + r) / 2;
    if (value(i, m) < value(j, m))
        swap(i, j);
    if (l == r)
        return;
    if (value(i, l) < value(j, l))
        add(c, p * 2, l, m, i);
    else if (value(i, r) < value(j, r))
        add(c, p * 2 + 1, m + 1, r, i);
}
ll query(int c, int p, int l, int r, int x)
{
    int i = tr[c][p];
    if (!i)
        return inf;
    ll ans = value(i, x);
    if (l == r)
        return ans;
    int m = (l + r) / 2;
    if (x <= m)
        return min(ans, query(c, p * 2, l, m, x));
    return min(ans, query(c, p * 2 + 1, m + 1, r, x));
}
int main()
{
    int n;
    cin >> n;
    ll d = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c, x;
        ll f;
        cin >> c >> x >> f >> k[i] >> b[i];
        d = (i == 1 ? 0 : query(c ^ 1, 1, 1, V, x));
        if (d == inf)
            continue;
        d += f;
        b[i] += d;
        add(c, 1, 1, V, i);
    }
    cout << (d == inf ? -1 : d);
}
