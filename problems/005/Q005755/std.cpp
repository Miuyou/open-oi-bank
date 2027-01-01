#include <bits/stdc++.h>
using namespace std;
const int N = 5010, p = 998244353;
long long f[N], g[N];
int main()
{
    int n, k;
    cin >> n >> k;
    f[n] = 1;
    for (int i = 1; i <= n - 2; ++i)
    {
        for (int j = 0; j <= n; ++j)
        {
            g[j] = f[j + 1] * (j + 1) % p;
            if (j)
                g[j] = (g[j] + f[j - 1] * (n - j + 1)) % p;
        }
        copy(g, g + n + 1, f);
    }
    cout << f[k];
}
