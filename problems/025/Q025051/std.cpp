#include <bits/stdc++.h>
using namespace std;
struct Task
{
    int r, a, b, c, p, q;
} a[35];
int f[1010];

int main()
{
    int n, t, ans = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        auto &u = a[i];
        cin >> u.r >> u.a >> u.b >> u.c >> u.p >> u.q;
    }
    for (int d = 0; d <= 100; ++d)
    {
        fill(f, f + t + 1, 0);
        int left = t;
        for (int i = 1; i <= n; ++i)
        {
            auto u = a[i];
            left -= u.r;
            if (left < 0)
                break;
            int x = u.a + (u.p > d ? u.c : 0);
            int y = u.b + (u.q > d ? u.c : 0);
            for (int j = left; j >= 0; --j)
            {
                if (j >= x)
                    f[j] = max(f[j], f[j - x] + u.p);
                if (j >= y)
                    f[j] = max(f[j], f[j - y] + u.q);
            }
            ans = max(ans, f[left] - d);
        }
    }
    cout << ans;
}
