#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int w[100010], f[5010];
bool on[100010];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    f[0] = 1;
    while (q--)
    {
        int x;
        cin >> x;
        int c = w[x];
        if (on[x])
        {
            for (int j = c; j <= m; ++j)
            {
                f[j] = (f[j] - f[j - c] + mod) % mod;
                if (j >= 2 * c)
                    f[j] = (f[j] - f[j - 2 * c] + mod) % mod;
            }
        }
        else
        {
            for (int j = m; j >= c; --j)
            {
                f[j] = (f[j] + f[j - c]) % mod;
                if (j >= 2 * c)
                    f[j] = (f[j] + f[j - 2 * c]) % mod;
            }
        }
        on[x] = !on[x];
        cout << f[m] << '\n';
    }
}
