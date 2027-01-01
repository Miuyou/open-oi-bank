#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
struct Show
{
    long long l, r;
    int id;
    bool operator<(const Show &b) const
    {
        return l < b.l;
    }
} a[N];
int f[19][N], best[N], ans[N];
int main()
{
    int n, T;
    cin >> n >> T;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        if (r < l)
            r += T;
        a[i] = {l, r, i};
        a[n + i] = {l + T, 1LL * r + T, 0};
    }
    int m = 2 * n;
    sort(a + 1, a + m + 1);
    for (int i = m; i >= 1; --i)
    {
        int j = best[i + 1];
        best[i] = (!j || a[i].r < a[j].r) ? i : j;
        int p = lower_bound(a + 1, a + m + 1, Show{a[i].r, 0, 0}) - a;
        f[0][i] = best[p];
    }
    for (int k = 1; k < 19; ++k)
        for (int i = 1; i <= m; ++i)
            f[k][i] = f[k - 1][f[k - 1][i]];
    for (int i = 1; i <= m; ++i)
    {
        if (!a[i].id)
            continue;
        int p = i, s = 1;
        for (int k = 18; k >= 0; --k)
        {
            int t = f[k][p];
            if (t && a[t].r <= a[i].l + T)
            {
                p = t;
                s += 1 << k;
            }
        }
        ans[a[i].id] = s;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
