#include <bits/stdc++.h>
using namespace std;
const int N = 6010, mod = 998244353, inv = 499122177;
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        long long p = 1;
        for (int j = i; j >= 2; --j)
        {
            long long q = p * inv % mod;
            f[j] = ((mod + 1 - p) * f[j] + q * (a + f[j - 1])) % mod;
            p = q;
        }
        f[1] = ((mod + 1 - p) * f[1] + p * a) % mod;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        ans = (ans + f[i] * c) % mod;
    }
    cout << ans;
}
