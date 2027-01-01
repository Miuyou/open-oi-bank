#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[1005];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    if (k > m)
    {
        cout << 0;
        return 0;
    }
    f[1] = m;
    for (int i = 2; i <= n; ++i)
    {
        for (int j = k; j; --j)
            f[j] = (f[j] * (j - 1) + f[j - 1] * (m - j + 1)) % mod;
    }
    cout << f[k];
}
