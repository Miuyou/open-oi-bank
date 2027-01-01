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
    long long n, ans = 0;
    cin >> n;
    for (long long i = 1; i * i <= n; ++i)
        if (n % i == 0)
        {
            ans += i * phi(n / i);
            if (i * i != n)
                ans += n / i * phi(i);
        }
    cout << ans;
}
