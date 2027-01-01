#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int a[N], mn[N * 4 + 10], startpos[N], L[N], ans[N];
vector<int> v[N];
void add(int p, int l, int r, int x, int t)
{
    if (l == r)
    {
        mn[p] = t;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(p * 2, l, m, x, t);
    else
        add(p * 2 + 1, m + 1, r, x, t);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
}
int get(int p, int l, int r, int x, int k)
{
    if (r < x || mn[p] >= k)
        return 0;
    if (l == r)
        return l;
    int m = (l + r) / 2, z = get(p * 2, l, m, x, k);
    if (z)
        return z;
    return get(p * 2 + 1, m + 1, r, x, k);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= q; ++i)
    {
        int r;
        cin >> L[i] >> r >> startpos[i];
        v[r].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        add(1, 1, n + 1, a[i], i);
        for (int j : v[i])
            ans[j] = get(1, 1, n + 1, startpos[j], L[j]);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
