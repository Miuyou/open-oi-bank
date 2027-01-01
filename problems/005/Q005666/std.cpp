#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m;

int f[N], s[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void init()
{
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        s[i] = 1;
    }
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return 0;
    if (s[x] < s[y])
        swap(x, y);
    f[y] = x;
    s[x] += s[y];
    return 1;
}

long long a[N], b[N], ans[M];
int x[M], y[M];
int main()
{
    cin >> n >> m;
    init();
    long long t = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = 1 - a[i];
        t += a[i];
    }
    t *= n - t;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i];
    for (int i = m; i; --i)
    {
        ans[i] = t;
        int p = find(x[i]), q = find(y[i]);
        if (p == q)
            continue;
        t -= a[p] * b[q] + a[q] * b[p];
        merge(p, q);
        int z = find(p);
        a[z] = a[p] + a[q];
        b[z] = b[p] + b[q];
    }
    for (int i = 1; i <= m; ++i)
        printf("%lld\n", ans[i]);
}
