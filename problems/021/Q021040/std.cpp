#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int a[N][N];
long long w[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    long long best = LLONG_MIN, ans = 0;
    for (int u = 1; u < n; ++u)
    {
        fill(w + 1, w + m + 1, 0);
        for (int d = u + 1; d <= n; ++d)
        {
            long long s = 0, v = LLONG_MIN, c = 0;
            for (int r = 1; r <= m; ++r)
            {
                long long x = w[r] - s;
                s += a[u][r] + a[d][r];
                if (r > 1)
                {
                    long long t = v + s + w[r];
                    if (t > best)
                    {
                        best = t;
                        ans = c;
                    }
                    else if (t == best)
                        ans += c;
                }
                if (x > v)
                {
                    v = x;
                    c = 1;
                }
                else if (x == v)
                    ++c;
                w[r] += a[d][r];
            }
        }
    }
    cout << best << " " << ans;
}
