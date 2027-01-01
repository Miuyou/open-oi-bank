#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
int a[N], c[N], last[N];
long long tr[N * 4];
void setval(int u, int l, int r, int i, long long v)
{
    if (l == r)
    {
        tr[u] = v;
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        setval(u * 2, l, m, i, v);
    else
        setval(u * 2 + 1, m + 1, r, i, v);
    tr[u] = min(tr[u * 2], tr[u * 2 + 1]);
}
long long get(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[u];
    int m = (l + r) / 2;
    long long s = inf;
    if (x <= m)
        s = min(s, get(u * 2, l, m, x, y));
    if (y > m)
        s = min(s, get(u * 2 + 1, m + 1, r, x, y));
    return s;
}
int main()
{
    int n, m;
    cin >> n >> m;
    long long bound = 0, f = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        last[i] = a[i] >= 2 ? i : last[i - 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        bound += a[i] + c[i];
    }
    int z = 0;
    for (int i = 1; i <= n; ++i)
    {
        setval(1, 1, n, i, f + c[i]);
        f = inf;
        int l = max(1, i - m + 1);
        if (!a[i])
            z = i;
        if (l <= z)
            f = get(1, 1, n, l, z);
        l = max(l, z + 1);
        int r = i, k = last[i];
        long long p = 1;
        while (r >= l)
        {
            if (k < l)
            {
                f = min(f, get(1, 1, n, l, r) + p);
                break;
            }
            if (k < r)
                f = min(f, get(1, 1, n, k + 1, r) + p);
            p *= a[k];
            if (p > bound)
                break;
            r = k;
            k = last[k - 1];
        }
    }
    cout << f;
}
