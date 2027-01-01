#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q;
long long a[N], b[N], t[4 * N];
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = abs(b[l]);
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    t[p] = gcd(t[p * 2], t[p * 2 + 1]);
}
void add(int p, int l, int r, int i, long long x)
{
    if (l == r)
    {
        b[i] += x;
        t[p] = abs(b[i]);
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        add(p * 2, l, m, i, x);
    else
        add(p * 2 + 1, m + 1, r, i, x);
    t[p] = gcd(t[p * 2], t[p * 2 + 1]);
}
long long query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int m = (l + r) / 2;
    long long ans = 0;
    if (x <= m)
        ans = query(p * 2, l, m, x, y);
    if (y > m)
        ans = gcd(ans, query(p * 2 + 1, m + 1, r, x, y));
    return ans;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 3; i <= n; ++i)
        b[i] = a[i] - 2 * a[i - 1] + a[i - 2];
    build(1, 1, n);
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            long long x, d;
            cin >> x >> d;
            auto g = [&](int i)
            {
                return l <= i && i <= r ? x + (i - l) * d : 0LL;
            };
            for (int i : set<int>{l, l + 1, r + 1, r + 2})
                if (3 <= i && i <= n)
                    add(1, 1, n, i, g(i) - 2 * g(i - 1) + g(i - 2));
        }
        else
            cout << (l + 2 <= r ? query(1, 1, n, l + 2, r) : 0) << "\n";
    }
}
