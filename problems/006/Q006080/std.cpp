#include <bits/stdc++.h>
using namespace std;
long long phi(long long n)
{
    long long ans = n;
    for (long long p = 2; p * p <= n; ++p)
        if (n % p == 0)
        {
            ans -= ans / p;
            while (n % p == 0)
                n /= p;
        }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
int main()
{
    long long n;
    cin >> n;
    if (n == 1)
    {
        cout << 0;
        return 0;
    }
    long long t = phi(n);
    if (n % 2)
        t /= 2;
    else
        n /= 2;
    cout << n % 998244353 * (t % 998244353) % 998244353;
}
