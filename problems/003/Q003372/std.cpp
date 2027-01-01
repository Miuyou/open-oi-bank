#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 8;
const int mod = 1000000007;
int f[2][N][31];
char a[15];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    f[0][0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a;
        int need = 0, ban = 0, p = i & 1, q = p ^ 1;
        for (int j = 0; j < m; ++j)
        {
            if (a[j] == 'K')
                need |= 1 << j;
            if (a[j] == '#')
                ban |= 1 << j;
        }
        for (int s = 0; s < (1 << m); ++s)
        {
            fill(f[p][s], f[p][s] + k + 1, 0);
            if ((s & (s << 1)) || (s & ban) || (s & need) != need)
                continue;
            int b = __builtin_popcount(s), mask = s | (s << 1) | (s >> 1);
            for (int t = 0; t < (1 << m); ++t)
            {
                if (t & mask)
                    continue;
                for (int j = b; j <= k; ++j)
                    f[p][s][j] = (f[p][s][j] + f[q][t][j - b]) % mod;
            }
        }
    }
    int ans = 0;
    for (int s = 0; s < (1 << m); ++s)
        ans = (ans + f[n & 1][s][k]) % mod;
    cout << ans;
}
