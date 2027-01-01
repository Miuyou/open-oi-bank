#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % m;
        a = a * a % m;
    }
    return ans;
}
int phi(int n)
{
    int ans = n;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            ans -= ans / i;
            while (n % i == 0)
                n /= i;
        }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
int main()
{
    int k, d;
    cin >> k >> d;
    int m = 9 * (k / gcd(k, d));
    if (gcd(m, 10) > 1)
    {
        cout << -1;
        return 0;
    }
    int n = phi(m), ans = n;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            while (n % i == 0)
                n /= i;
            while (ans % i == 0 && power(10, ans / i, m) == 1)
                ans /= i;
        }
    if (n > 1 && power(10, ans / n, m) == 1)
        ans /= n;
    cout << ans;
}
