#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, b, a[N];
long long ans[N];
struct query
{
    int x, y, id;
    bool operator<(const query &u) const
    {
        if (x / b != u.x / b)
            return x / b < u.x / b;
        return x / b % 2 ? y > u.y : y < u.y;
    }
} v[N];
int w[N], c[2][N], id[2][N];
long long s[2][N], sum;
void add(int k, int i, int d)
{
    int x = id[k][i], p = k ? 2 * n + 1 - x : x;
    long long z = 0;
    for (int j = p; j; j -= j & -j)
        z += 1LL * w[x] * c[k ^ 1][j] - s[k ^ 1][j];
    sum += (k ? -d : d) * z;
    for (int j = 2 * n + 1 - p; j <= 2 * n; j += j & -j)
    {
        c[k][j] += d;
        s[k][j] += w[x] * d;
    }
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= 2 * n; ++i)
    {
        cin >> a[i];
        w[i] = a[i];
    }
    sort(w + 1, w + 2 * n + 1);
    for (int i = 1; i <= 2 * n; ++i)
        id[(i - 1) / n][(i - 1) % n + 1] = lower_bound(w + 1, w + 2 * n + 1, a[i]) - w;
    b = sqrt(n);
    for (int i = 1; i <= q; ++i)
    {
        cin >> v[i].x >> v[i].y;
        v[i].id = i;
    }
    sort(v + 1, v + q + 1);
    int l = 0, r = 0;
    for (int i = 1; i <= q; ++i)
    {
        int x = v[i].x, y = v[i].y;
        while (l < x)
            add(0, ++l, 1);
        while (l > x)
            add(0, l--, -1);
        while (r < y)
            add(1, ++r, 1);
        while (r > y)
            add(1, r--, -1);
        ans[v[i].id] = sum;
    }
    for (int i = 1; i <= q; ++i)
    {
        cout << ans[i] << '\n';
    }
}
