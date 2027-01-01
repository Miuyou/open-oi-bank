#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, a[N], d[N], b[N * 2], q[N * 2], l, r, k;
long long f[N], g[N * 2], ans;
vector<int> v[N];
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        f[i] = a[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        ++d[x];
        ++d[y];
    }
    for (int i = 1; i <= n; ++i)
        if (d[i] == 1)
            q[++r] = i;
    while (l < r)
    {
        int x = q[++l];
        d[x] = 0;
        for (int y : v[x])
            if (d[y])
            {
                ans = max(ans, f[x] + f[y]);
                f[y] = max(f[y], f[x] + a[y]);
                if (--d[y] == 1)
                    q[++r] = y;
            }
    }
    int x = 1;
    while (!d[x])
        ++x;
    while (x)
    {
        b[++k] = x;
        d[x] = 0;
        int t = 0;
        for (int y : v[x])
            if (d[y])
                t = y;
        x = t;
    }
    for (int i = 1; i <= k; ++i)
        b[i + k] = b[i];
    l = 1;
    r = 0;
    long long sum = 0;
    for (int i = 1; i <= k * 2; ++i)
    {
        x = b[i];
        while (l <= r && q[l] <= i - k)
            ++l;
        if (l <= r)
            ans = max(ans, g[q[l]] + sum + f[x]);
        sum += a[x];
        g[i] = f[x] - sum;
        while (l <= r && g[q[r]] <= g[i])
            --r;
        q[++r] = i;
    }
    cout << ans;
}
