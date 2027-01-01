#include <bits/stdc++.h>
using namespace std;
int d[1000010], a[1000010], b[1000010], l[4010], r[4010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> l[i] >> r[i];
        ++d[l[i]];
        --d[r[i] + 1];
    }
    int sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        d[i] += d[i - 1];
        sum += d[i] > 0;
        a[i] = a[i - 1] + (d[i] == 1);
        b[i] = b[i - 1] + (d[i] == 2);
    }
    int ans = -1, x = 0, y = 0;
    for (int i = 1; i <= q; ++i)
        for (int j = i + 1; j <= q; ++j)
        {
            int u = max(l[i], l[j]), v = min(r[i], r[j]);
            int c = sum - a[r[i]] + a[l[i] - 1] - a[r[j]] + a[l[j] - 1];
            if (u <= v)
                c -= b[v] - b[u - 1];
            if (c > ans)
            {
                ans = c;
                x = i;
                y = j;
            }
        }
    cout << ans << " " << x << " " << y;
}
