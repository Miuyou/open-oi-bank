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
    int n, k, r;
    cin >> n >> k >> r >> mod;
    long long ans = C(k, r);
    for (int i = r; i < k; ++i)
        ans = ans * (n - i) % mod;
    cout << ans << "\n";
}
