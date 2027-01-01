#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], v[N], x[N], y[N], p[4 * N], m;
long long d[4 * N], s[4 * N];
int id(int a)
{
    return lower_bound(p, p + m, a) - p;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &l[i], &r[i], &v[i]);
        p[m++] = l[i];
        p[m++] = r[i];
    }
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        p[m++] = x[i];
        p[m++] = y[i];
    }
    sort(p, p + m);
    m = unique(p, p + m) - p;
    for (int i = 1; i <= n; ++i)
    {
        d[id(l[i])] += v[i];
        d[id(r[i])] -= v[i];
    }
    long long sum = 0;
    for (int i = 0; i + 1 < m; ++i)
    {
        sum += d[i];
        s[i + 1] = s[i] + sum * (p[i + 1] - p[i]);
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", s[id(y[i])] - s[id(x[i])]);
}
