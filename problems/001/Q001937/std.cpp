#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    long long n, k;
    int m;
    cin >> n >> k >> m;
    long long ans = 1 % m;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        int e = 0;
        while (n % p == 0)
        {
            n /= p;
            ++e;
        }
        ans = ans * power(p % m, (k - e % k) % k, m) % m;
    }
    if (n > 1)
        ans = ans * power(n % m, k - 1, m) % m;
    cout << ans;
}
