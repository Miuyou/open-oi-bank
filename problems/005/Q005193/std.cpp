#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int l[N], r[N], h[N], a[N], c[N], sz[N], tot;
long long sum[N];
void up(int x)
{
    h[x] = max(h[l[x]], h[r[x]]) + 1;
    sz[x] = sz[l[x]] + sz[r[x]] + c[x];
    sum[x] = sum[l[x]] + sum[r[x]] + 1LL * a[x] * c[x];
}
int leftrot(int x)
{
    int y = r[x];
    r[x] = l[y];
    l[y] = x;
    up(x);
    up(y);
    return y;
}
int rightrot(int x)
{
    int y = l[x];
    l[x] = r[y];
    r[y] = x;
    up(x);
    up(y);
    return y;
}
int insert(int x, int v)
{
    if (!x)
    {
        x = ++tot;
        a[x] = v;
        c[x] = 1;
    }
    else if (a[x] == v)
        ++c[x];
    else if (v < a[x])
        l[x] = insert(l[x], v);
    else
        r[x] = insert(r[x], v);
    up(x);
    if (h[l[x]] - h[r[x]] > 1)
    {
        int y = l[x];
        if (h[r[y]] > h[l[y]])
            l[x] = leftrot(y);
        return rightrot(x);
    }
    if (h[r[x]] - h[l[x]] > 1)
    {
        int y = r[x];
        if (h[l[y]] > h[r[y]])
            r[x] = rightrot(y);
        return leftrot(x);
    }
    return x;
}
long long get(int x, int k)
{
    if (k <= sz[l[x]])
        return get(l[x], k);
    if (k > sz[l[x]] + c[x])
        return get(r[x], k - sz[l[x]] - c[x]);
    return a[x];
}
long long dist(int x, long long v)
{
    if (!x)
        return 0;
    if (a[x] <= v)
        return v * sz[l[x]] - sum[l[x]] + (v - a[x]) * c[x] + dist(r[x], v);
    return sum[r[x]] - v * sz[r[x]] + (a[x] - v) * c[x] + dist(l[x], v);
}
int main()
{
    int n, root = 0;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        root = insert(root, x);
        printf("%lld%c", dist(root, get(root, (i + 1) / 2)), i == n ? '\n' : ' ');
    }
}
