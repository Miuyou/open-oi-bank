#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
long long a[N], f[N], best[2][N];
void work(int n, int p)
{
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    f[0] = 0;
    for (int t = 1; t <= n; ++t)
    {
        best[p][t] = LLONG_MIN;
        for (int j = t; j >= 0; --j)
        {
            long long v = LLONG_MIN;
            if (j)
                v = f[j - 1] + t * a[j];
            if (j < t)
                v = max(v, f[j] + t * a[n - t + j + 1]);
            f[j] = v;
            best[p][t] = max(best[p][t], v);
        }
    }
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    work(n, 0);
    work(m, 1);
    long long ans = LLONG_MIN, sum = LLONG_MIN;
    for (int i = max(0, k - m); i <= min(k, n); ++i)
    {
        long long x = best[0][i], y = best[1][k - i], v = min(x, y);
        if (v > ans || (v == ans && x + y > sum))
            ans = v, sum = x + y;
    }
    cout << ans << " " << sum;
}
