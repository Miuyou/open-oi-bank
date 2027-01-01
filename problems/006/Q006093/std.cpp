#include <bits/stdc++.h>
using namespace std;
long long f[62][2], g[62][2];
int main()
{
    long long n;
    int p, k;
    cin >> n >> p >> k;
    f[0][0] = 1;
    while (n)
    {
        int d = n % p;
        memset(g, 0, sizeof g);
        for (int i = 0; i <= k; ++i)
            for (int j = 0; j <= 1; ++j)
            {
                int c = d + 1 - j;
                g[i][0] += f[i][j] * c;
                if (i < k && n >= p)
                    g[i + 1][1] += f[i][j] * (p - c);
            }
        memcpy(f, g, sizeof f);
        n /= p;
    }
    cout << f[k][0];
}
