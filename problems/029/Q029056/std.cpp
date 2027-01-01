#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 30000 + 10, M = 120 + 1;
const ll neg = -(1LL << 60);
struct Order
{
    int t, v;
};
vector<Order> tr[4 * N];
int n, q, C, t[N], st[N], val[N], L[N], R[N];

void add(int p, int l, int r, int x, int y, Order a)
{
    if (x <= l && r <= y)
    {
        tr[p].push_back(a);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(p * 2, l, mid, x, y, a);
    if (y > mid)
        add(p * 2 + 1, mid + 1, r, x, y, a);
}

void solve(int p, int l, int r, const ll old[])
{
    ll f[M];
    copy(old, old + C + 1, f);
    for (auto a : tr[p])
    {
        for (int j = C; j >= a.t; --j)
            if (f[j - a.t] != neg)
                f[j] = max(f[j], f[j - a.t] + a.v);
    }
    if (l == r)
    {
        if (L[l] == -1)
            return;
        int pos = L[l];
        for (int j = L[l] + 1; j <= R[l]; ++j)
            if (f[j] > f[pos])
                pos = j;
        if (f[pos] == neg)
            cout << "NONE\n";
        else
            cout << f[pos] << " " << pos << "\n";
        return;
    }
    int mid = (l + r) / 2;
    solve(p * 2, l, mid, f);
    solve(p * 2 + 1, mid + 1, r, f);
}

int main()
{
    cin >> n >> q >> C;
    for (int i = 1; i <= n; ++i)
        cin >> t[i];
    for (int i = 1; i <= q; ++i)
    {
        int op, x;
        cin >> op;
        L[i] = -1;
        if (op == 1)
        {
            cin >> x >> val[x];
            st[x] = i;
        }
        else if (op == 2)
        {
            cin >> x;
            add(1, 1, q, st[x], i - 1, {t[x], val[x]});
            st[x] = 0;
        }
        else
        {
            cin >> L[i] >> R[i];
        }
    }
    for (int x = 1; x <= n; ++x)
        if (st[x])
            add(1, 1, q, st[x], q, {t[x], val[x]});
    ll f[M];
    f[0] = 0;
    fill(f + 1, f + C + 1, neg);
    solve(1, 1, q, f);
    return 0;
}
