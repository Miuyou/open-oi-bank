#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
char s[3010], p[110];
int f[110][110];
int main()
{
    int n, m, k;
    cin >> n >> m >> k >> (s + 1) >> (p + 1);
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        for (int j = min(i, m); j >= 1; --j)
        {
            if (s[i] != p[j])
                continue;
            for (int t = c; t <= k; ++t)
                f[j][t] = (f[j][t] + f[j - 1][t - c]) % mod;
        }
    }
    cout << f[m][k];
}
