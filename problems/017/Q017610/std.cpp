#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int sum[N][2][2];
int main()
{
    int n, d[2], c;
    string s;
    cin >> n >> d[0] >> d[1] >> c >> s;
    for (int i = 1; i <= n; ++i)
    {
        int f[2] = {};
        if (s[i - 1] == '0')
        {
            if (i <= c)
                f[i % 2] = 1;
            for (int p = 0; p < 2; ++p)
                for (int t = 0; t < 2; ++t)
                {
                    int q = (i + t) % 2, l = max(0, i - d[p] - 1);
                    int w = (sum[i - 1][p][q] - sum[l][p][q] + mod) % mod;
                    f[t] = (f[t] + w) % mod;
                }
        }
        for (int p = 0; p < 2; ++p)
            for (int q = 0; q < 2; ++q)
            {
                sum[i][p][q] = sum[i - 1][p][q];
                if (i % 2 == q)
                    sum[i][p][q] = (sum[i][p][q] + f[p]) % mod;
            }
        if (i == n)
            cout << (f[0] + f[1]) % mod;
    }
}
