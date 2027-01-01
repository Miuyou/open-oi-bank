#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, a[N], b[N], id[N], L[N], R[N], v[N], tmp[N], ans[N];
long long s[N], k[N];
bool cmp(int x, int y)
{
    return a[x] < a[y];
}
void add(int x, int d)
{
    for (; x <= n; x += x & -x)
        s[x] += d;
}
long long get(int x)
{
    long long z = 0;
    for (; x; x -= x & -x)
        z += s[x];
    return z;
}
void work(int l, int r, int x, int y)
{
    if (x > y)
        return;
    if (l == r)
    {
        for (int i = x; i <= y; ++i)
            ans[v[i]] = a[id[l]];
        return;
    }
    int m = (l + r) / 2, p = x - 1, t = y + 1;
    for (int i = l; i <= m; ++i)
        add(id[i], b[id[i]]);
    for (int i = x; i <= y; ++i)
    {
        int j = v[i];
        long long d = get(R[j]) - get(L[j] - 1);
        if (k[j] <= d)
            tmp[++p] = j;
        else
        {
            k[j] -= d;
            tmp[--t] = j;
        }
    }
    for (int i = l; i <= m; ++i)
        add(id[i], -b[id[i]]);
    for (int i = x; i <= y; ++i)
        v[i] = tmp[i];
    work(l, m, x, p);
    work(m + 1, r, t, y);
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    sort(id + 1, id + n + 1, cmp);
    id[n + 1] = n + 1;
    a[n + 1] = -1;
    for (int i = 1; i <= q; ++i)
    {
        cin >> L[i] >> R[i] >> k[i];
        v[i] = i;
    }
    work(1, n + 1, 1, q);
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
