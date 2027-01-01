#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 8;
const int mod = 1000000007;
int f[2][N];
char a[10];
int main()
{
    int n, m;
    cin >> n >> m;
    int all = (1 << m) - 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a;
        int one = 0, zero = 0;
        for (int j = 0; j < m; ++j)
        {
            if (a[j] == '1')
                one |= 1 << j;
            if (a[j] == '0')
                zero |= 1 << j;
        }
        for (int s = 0; s <= all; ++s)
        {
            int &x = f[i & 1][s];
            x = 0;
            if ((s & one) != one || (s & zero))
                continue;
            if (i == 1)
            {
                x = 1;
                continue;
            }
            for (int t = 0; t <= all; ++t)
            {
                int u = s & t, w = all ^ (s | t);
                if ((u & (u << 1)) || (w & (w << 1)))
                    continue;
                x = (x + f[(i - 1) & 1][t]) % mod;
            }
        }
    }
    int ans = 0;
    for (int s = 0; s <= all; ++s)
        ans = (ans + f[n & 1][s]) % mod;
    cout << ans;
}
