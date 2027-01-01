#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
int f[N], lst[N];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int v = f[(x - 1) % k], t = x % k;
        f[t] = (1LL * f[t] + v - lst[x] + mod) % mod;
        lst[x] = v;
    }
    cout << (f[0] + mod - 1) % mod;
}
