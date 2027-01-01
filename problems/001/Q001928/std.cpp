#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k, ans = 1;
    cin >> n >> k;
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
        int t = (e + k - 1) / k;
        while (t--)
            ans *= p;
    }
    cout << ans * n;
}
