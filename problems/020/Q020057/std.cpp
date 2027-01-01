#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n, k, r;
    cin >> n >> k >> r;
    if (r > k)
    {
        cout << "0 0";
        return 0;
    }
    vector<long long> f(k + 1), g(k + 1);
    f[r] = g[r] = 1;
    for (int i = r + 1; i <= n; ++i)
    {
        for (int j = min(i, k); j >= 1; --j)
        {
            f[j] = (f[j - 1] + j * f[j]) % mod;
            g[j] = (g[j - 1] + (i - 1) * g[j]) % mod;
        }
        f[0] = g[0] = 0;
    }
    cout << f[k] << " " << g[k];
}
