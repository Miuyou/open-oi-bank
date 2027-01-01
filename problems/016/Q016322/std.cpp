#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct query
{
    int l, r, id, b;
    bool operator<(const query &x) const
    {
        if (b != x.b)
            return b < x.b;
        return b % 2 ? r > x.r : r < x.r;
    }
} q[N];
int a[N], c[N], b[N], h;
pair<int, int> ans[N];
void add(int x)
{
    ++c[x];
    ++b[c[x]];
    if (b[h + 1] >= h + 1)
        ++h;
}
void del(int x)
{
    --b[c[x]];
    --c[x];
    if (b[h] < h)
        --h;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int len = sqrt(n);
    for (int i = 1; i <= m; ++i)
    {
        cin >> q[i].l >> q[i].r;
        q[i].id = i;
        q[i].b = (q[i].l - 1) / len;
    }
    sort(q + 1, q + m + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (l > q[i].l)
            add(a[--l]);
        while (r < q[i].r)
            add(a[++r]);
        while (l < q[i].l)
            del(a[l++]);
        while (r > q[i].r)
            del(a[r--]);
        ans[q[i].id] = {h, b[h]};
    }
    for (int i = 1; i <= m; ++i)
        cout << ans[i].first << " " << ans[i].second << "\n";
}
