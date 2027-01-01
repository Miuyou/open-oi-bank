#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
int mn[N], p[N], cnt, d[200010];
long long a[200010];
int main()
{
    int q, m = 1;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        long long y;
        cin >> a[i] >> y;
        d[i] = y - a[i];
        m = max(m, d[i]);
    }
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
            mn[i] = p[++cnt] = i;
        for (int j = 1; j <= cnt && p[j] <= mn[i] && p[j] <= m / i; ++j)
            mn[i * p[j]] = p[j];
    }
    for (int i = 1; i <= q; ++i)
    {
        long long ans = N;
        for (int x = d[i]; x > 1;)
        {
            int y = mn[x];
            ans = min(ans, (y - a[i] % y) % y);
            while (x % y == 0)
                x /= y;
        }
        cout << (ans == N ? -1 : ans) << "\n";
    }
}
