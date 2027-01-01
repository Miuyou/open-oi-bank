#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int d[N], a[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    fill(d + 1, d + n + 1, q + 1);
    for (int i = 1; i <= q; ++i)
    {
        int x;
        scanf("%d", &x);
        d[x] = min(d[x], i);
    }
    for (int i = 1; i <= n; ++i)
        a[i] = d[i];
    int last = q, edge = 0, all = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        last = min(last, max(d[x], d[y]) - 1);
        edge = max(edge, min(d[x], d[y]));
        a[x] = min(a[x], d[y]);
        a[y] = min(a[y], d[x]);
    }
    for (int i = 1; i <= n; ++i)
        all = max(all, a[i]);
    cout << last << " " << (edge > q ? -1 : edge) << " " << (all > q ? -1 : all);
}
