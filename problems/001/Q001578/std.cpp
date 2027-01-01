#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], p[N], q[N], u[N];
long long countle(int f[], int n, int g[], int m, long long x)
{
    long long ans = 0;
    int j = x < 0 ? 0 : m;
    for (int i = 1; i <= n; ++i)
    {
        if (x < 0)
        {
            while (j < m && 1LL * f[i] * g[j + 1] <= x)
                ++j;
        }
        else
        {
            while (j && 1LL * f[i] * g[j] > x)
                --j;
        }
        ans += j;
    }
    return ans;
}
int main()
{
    int n, m, t = 0, s = 0;
    long long k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int j = 1; j <= m; ++j)
        scanf("%d", &b[j]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + m + 1);
    for (int i = 1; i <= n; ++i)
        if (a[i] >= 0)
            p[++t] = a[i];
    for (int i = n; i >= 1; --i)
        if (a[i] < 0)
            q[++s] = -a[i];
    for (int j = 1; j <= m; ++j)
        u[j] = -b[m - j + 1];
    long long l = -1000000000000000000LL, r = -l;
    while (l < r)
    {
        long long mid = l + (r - l) / 2;
        if (countle(p, t, b, m, mid) + countle(q, s, u, m, mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
