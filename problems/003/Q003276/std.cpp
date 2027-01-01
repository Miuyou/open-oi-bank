#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[2][210];
int main()
{
    int n, c;
    cin >> n >> c;
    fill(f[0] + 1, f[0] + c + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        long long p, q, h;
        int b, s, r = i & 1;
        cin >> p >> q >> b >> s >> h;
        for (int j = 0; j <= c; ++j)
        {
            long long &v = f[r][j];
            v = -inf;
            for (int k = max(0, j - b); k <= min(c, j + s); ++k)
            {
                if (f[r ^ 1][k] == -inf)
                    continue;
                long long t = (k - j) * (j >= k ? p : q);
                v = max(v, f[r ^ 1][k] + t - j * h);
            }
        }
    }
    cout << f[n & 1][0];
}
