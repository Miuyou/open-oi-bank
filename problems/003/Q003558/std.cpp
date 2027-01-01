#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N], b[N], s[N], f[N];
int t[N * 4];
long long val(int i, int x)
{
    return a[i] * s[x] + b[i];
}
void insert(int p, int l, int r, int i)
{
    if (!t[p])
    {
        t[p] = i;
        return;
    }
    int mid = (l + r) / 2;
    if (val(i, mid) < val(t[p], mid))
        swap(i, t[p]);
    if (l == r)
        return;
    if (val(i, l) < val(t[p], l))
        insert(p * 2, l, mid, i);
    else if (val(i, r) < val(t[p], r))
        insert(p * 2 + 1, mid + 1, r, i);
}
long long query(int p, int l, int r, int x)
{
    if (!t[p])
        return LLONG_MAX;
    long long v = val(t[p], x);
    if (l == r)
        return v;
    int mid = (l + r) / 2;
    if (x <= mid)
        return min(v, query(p * 2, l, mid, x));
    return min(v, query(p * 2 + 1, mid + 1, r, x));
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d%lld%lld", &w, &a[i], &b[i]);
        s[i] = s[i - 1] + w;
    }
    for (int i = 1; i <= n; ++i)
    {
        b[i] += f[i - 1] - a[i] * s[i - 1];
        insert(1, 1, n, i);
        f[i] = query(1, 1, n, i);
    }
    cout << f[n];
}
