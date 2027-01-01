#include <bits/stdc++.h>
using namespace std;
const int N = 30010, M = 180;
int n, q, b, m, a[N], id[N], f[M][N], g[M][M], s[M][M];
int cnt[M], sum[M], tmp[N];
void add(int i, int x, int d)
{
    for (int j = id[i]; j <= m; ++j)
    {
        f[j][x] += d;
        g[j][id[x]] += d;
        s[j][id[x]] += d * x;
    }
}
void put(int l, int r, int d)
{
    for (int i = l; i <= r; ++i)
    {
        int x = a[i];
        tmp[x] += d;
        cnt[id[x]] += d;
        sum[id[x]] += d * x;
    }
}
int query(int l, int r)
{
    int x = id[l], y = id[r] - 1, len = r - l + 1;
    if (y < x)
    {
        y = x;
        put(l, r, 1);
    }
    else
    {
        put(l, x * b, 1);
        put(y * b + 1, r, 1);
    }
    int k = (len + 1) / 2, c = 0, z = 0, tot = 0, ans = 0;
    for (int j = 1; j <= m; ++j)
    {
        int d = g[y][j] - g[x][j] + cnt[j], w = s[y][j] - s[x][j] + sum[j];
        tot += w;
        if (ans)
            continue;
        if (c + d < k)
        {
            c += d;
            z += w;
            continue;
        }
        for (int i = (j - 1) * b + 1; i <= min(n, j * b); ++i)
        {
            int t = f[y][i] - f[x][i] + tmp[i];
            if (c + t >= k)
            {
                ans = i;
                break;
            }
            c += t;
            z += t * i;
        }
    }
    if (id[l] == id[r])
        put(l, r, -1);
    else
    {
        put(l, x * b, -1);
        put(y * b + 1, r, -1);
    }
    cout << ans << ' ' << tot - 2 * z + (2 * c - len) * ans << '\n';
    return ans;
}
int main()
{
    cin >> n >> q;
    b = sqrt(n) + 1;
    m = (n + b - 1) / b;
    for (int i = 1; i <= n; ++i)
        id[i] = (i - 1) / b + 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(i, a[i], 1);
    }
    int ans = 0;
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        x ^= ans;
        y ^= ans;
        if (t == 1)
        {
            add(x, a[x], -1);
            a[x] = y;
            add(x, y, 1);
        }
        else
            ans = query(x, y);
    }
}
