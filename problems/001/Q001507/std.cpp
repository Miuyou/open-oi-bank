#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int w[N], a[N], tr[N * 4];
int best(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (w[a[x]] <= w[a[y]])
        return x;
    return y;
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        tr[u] = l;
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    tr[u] = best(tr[u * 2], tr[u * 2 + 1]);
}
void change(int u, int l, int r, int x, int v)
{
    if (l == r)
    {
        tr[u] = v;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(u * 2, l, m, x, v);
    else
        change(u * 2 + 1, m + 1, r, x, v);
    tr[u] = best(tr[u * 2], tr[u * 2 + 1]);
}
int main()
{
    int n, t;
    long long ans = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &w[i]);
        a[i] = i;
    }
    build(1, 1, n);
    for (int i = 1; i <= t; ++i)
    {
        int p = tr[1];
        ans += 2 * (p - i);
        swap(a[i], a[p]);
        change(1, 1, n, i, 0);
        if (p != i)
            change(1, 1, n, p, p);
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
