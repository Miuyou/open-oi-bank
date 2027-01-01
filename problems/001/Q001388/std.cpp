#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n, m, q;
    long long ans = 0;
    cin >> n >> m >> q;
    while (q--)
    {
        long long i, j, v;
        cin >> i >> j >> v;
        long long a = i * (n - i + 1) % mod * j % mod * (m - j + 1) % mod;
        long long b = (i - 1) * (n - i) % mod * (j - 1) % mod * (m - j) % mod;
        ans = (ans + (a - b + mod) % mod * v) % mod;
        cout << ans << "\n";
    }
}
