#include <bits/stdc++.h>
using namespace std;
int main()
{
    const int mod = 998244353;
    long long n, m;
    cin >> n >> m;
    long long ans = m % mod, a = (m - 1) % mod;
    for (--n; n; n >>= 1)
    {
        if (n & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    cout << ans;
}
