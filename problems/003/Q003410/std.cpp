#include <bits/stdc++.h>
using namespace std;
long long f[20][11];
char s[15];
bool ok[10];
int main()
{
    int n;
    long long k;
    cin >> n >> k >> s;
    for (int i = 0; s[i]; ++i)
        ok[s[i] - '0'] = 1;
    for (int p = 0; p <= 10; ++p)
        f[0][p] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int p = 0; p <= 10; ++p)
        {
            for (int d = 0; d < 10; ++d)
            {
                if (!ok[d] || d == p || (p == 10 && !d))
                    continue;
                f[i][p] += f[i - 1][d];
            }
        }
    }
    int m = 1;
    while (m <= n && k > f[m][10])
    {
        k -= f[m][10];
        ++m;
    }
    if (m > n)
    {
        cout << -1;
        return 0;
    }
    int p = 10;
    for (int i = m; i; --i)
    {
        for (int d = 0; d < 10; ++d)
        {
            if (!ok[d] || d == p || (p == 10 && !d))
                continue;
            if (k > f[i - 1][d])
                k -= f[i - 1][d];
            else
            {
                cout << d;
                p = d;
                break;
            }
        }
    }
}
