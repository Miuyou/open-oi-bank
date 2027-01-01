#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 9;
const int mod = 1000000007;
int f[2][N];
char a[15];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a;
        int ban = 0;
        for (int j = 0; j < m; ++j)
            if (a[j] == '#')
                ban |= 1 << j;
        for (int s = 0; s < (1 << m); ++s)
        {
            int &x = f[i & 1][s];
            x = 0;
            if ((s & ban) || (s & (s << 1)))
                continue;
            for (int t = 0; t < (1 << m); ++t)
            {
                if (s & t)
                    continue;
                x = (x + f[(i - 1) & 1][t]) % mod;
            }
        }
    }
    int ans = 0;
    for (int s = 0; s < (1 << m); ++s)
        ans = (ans + f[n & 1][s]) % mod;
    cout << ans;
}
