#include <bits/stdc++.h>
using namespace std;
int mod;
int C(int n, int k)
{
    if (k < 0 || k > n)
        return 0;
    vector<int> f(k + 1);
    f[0] = 1 % mod;
    for (int i = 1; i <= n; ++i)
        for (int j = min(i, k); j > 0; --j)
            f[j] = (f[j] + f[j - 1]) % mod;
    return f[k];
}
int main()
{
    int a, b, t;
    cin >> a >> b >> t >> mod;
    int p = (t + 2) / 2, q = (t + 1) / 2;
    long long x = 1LL * C(a - 1, p - 1) * C(b - 1, q - 1);
    long long y = 1LL * C(a - 1, q - 1) * C(b - 1, p - 1);
    cout << (x + y) % mod << "\n";
}
