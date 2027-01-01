#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int a[205], f[100005], g[100005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int j = a[i]; j <= k; ++j)
            f[j] = (f[j] + f[j - a[i]]) % mod;
    }
    for (int j = 1; j <= k; ++j)
        for (int i = 1; i <= n; ++i)
            if (a[i] <= j)
                g[j] = (g[j] + g[j - a[i]]) % mod;
    cout << f[k] << " " << g[k];
}
