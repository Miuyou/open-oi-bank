#include <bits/stdc++.h>
using namespace std;
struct group
{
    int x, c;
};
group a[32], b[32];
int main()
{
    int n, x, m = 0, best = 1 << 30;
    long long ans = 0;
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
    {
        int v, t = 1;
        scanf("%d", &v);
        b[1] = {v, 1};
        for (int j = 1; j <= m; ++j)
        {
            int y = a[j].x & v;
            if (y == b[t].x)
                b[t].c += a[j].c;
            else
                b[++t] = {y, a[j].c};
        }
        m = t;
        for (int j = 1; j <= m; ++j)
        {
            a[j] = b[j];
            int d = abs(a[j].x - x);
            if (d < best)
                best = d, ans = 0;
            if (d == best)
                ans += a[j].c;
        }
    }
    cout << best << " " << ans;
}
