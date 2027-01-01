#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[4005], g[4005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, sum = 0;
        cin >> a;
        for (int j = 0; j <= k; ++j)
        {
            sum = (sum + f[j]) % mod;
            if (j > a)
                sum = (sum - f[j - a - 1] + mod) % mod;
            g[j] = sum;
        }
        for (int j = 0; j <= k; ++j)
            f[j] = g[j];
    }
    cout << f[k];
}
