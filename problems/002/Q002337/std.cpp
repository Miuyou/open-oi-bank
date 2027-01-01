#include <bits/stdc++.h>
using namespace std;
const int N = 605;
const int mod = 1000000007;
const int inf = 1000000000;
struct Node
{
    int d, c;
} f[3][N];
int all[N], ok[N];
int main()
{
    int n, m, zero = 0;
    cin >> n >> m;
    for (int t = 0; t < 3; ++t)
    {
        for (int j = 0; j <= m; ++j)
            f[t][j] = {inf, 0};
        f[t][1] = {0, 1};
    }
    all[1] = ok[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            all[j] = (all[j] + all[j - 1]) % mod;
            if (!x)
            {
                zero = 1;
                ok[j] = 0;
                for (int t = 0; t < 3; ++t)
                    f[t][j] = {inf, 0};
                continue;
            }
            ok[j] = (ok[j] + ok[j - 1]) % mod;
            int a[3] = {};
            while (x % 2 == 0)
                ++a[0], x /= 2;
            while (x % 5 == 0)
                ++a[1], x /= 5;
            a[2] = a[0] + a[1];
            for (int t = 0; t < 3; ++t)
            {
                Node p = f[t][j], q = f[t][j - 1];
                if (p.d > q.d)
                    p = q;
                else if (p.d == q.d)
                    p.c = (p.c + q.c) % mod;
                if (p.d != inf)
                    p.d += a[t];
                f[t][j] = p;
            }
        }
    }
    int z = min(f[0][m].d, f[1][m].d);
    if (zero)
        z = min(z, 1);
    int ans = 0;
    for (int i = 0; i < 2; ++i)
        if (f[i][m].d == z)
            ans = (ans + f[i][m].c) % mod;
    if (f[2][m].d == 2 * z)
        ans = (ans - f[2][m].c + mod) % mod;
    if (z == 1)
        ans = ((ans + all[m]) % mod - ok[m] + mod) % mod;
    cout << z << " " << ans;
}
