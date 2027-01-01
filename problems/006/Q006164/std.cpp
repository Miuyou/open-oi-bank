#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
unordered_map<int, int> f;
long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
int solve(int n)
{
    if (n == 1)
        return 1;
    if (f.count(n))
        return f[n];
    long long ans = power(2, n - 1) - 1;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            ans -= solve(i);
            if (i * i != n)
                ans -= solve(n / i);
        }
    return f[n] = (ans % mod + mod) % mod;
}
int main()
{
    int n, x;
    cin >> n >> x;
    cout << (n % x ? 0 : solve(n / x));
}
