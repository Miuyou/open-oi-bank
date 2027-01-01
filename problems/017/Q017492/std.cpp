#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
long long tr[N * 4];
int n;
void add(int u, int l, int r, int i, long long x)
{
    tr[u] = min(tr[u], x);
    if (l == r)
        return;
    int m = (l + r) / 2;
    if (i <= m)
        add(u * 2, l, m, i, x);
    else
        add(u * 2 + 1, m + 1, r, i, x);
}
long long query(int u, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return tr[u];
    int m = (l + r) / 2;
    long long x = inf;
    if (a <= m)
        x = query(u * 2, l, m, a, b);
    if (b > m)
        x = min(x, query(u * 2 + 1, m + 1, r, a, b));
    return x;
}
long long get(int a, int b)
{
    if (a > b)
        return inf;
    return query(1, 0, n, a - 1, b - 1);
}
int main()
{
    cin >> n;
    fill(tr, tr + N * 4, inf);
    add(1, 0, n, 0, 0);
    long long f = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c, l, r, d, L, R, D;
        cin >> c >> l >> r >> d >> L >> R >> D;
        f = min(get(max(l, L - d), min(r, R - d)), get(max(L, l - D), min(R, r - D)));
        if (f != inf)
            f += c;
        add(1, 0, n, i, f);
    }
    cout << (f == inf ? -1 : f);
}
