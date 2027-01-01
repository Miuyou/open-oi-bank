#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int ans = 0;
    for (long long p = 2; p * p <= n; ++p)
        if (n % p == 0)
        {
            int k = 0;
            while (n % p == 0)
            {
                n /= p;
                k++;
            }
            for (int i = 1; i <= k; ++i)
            {
                k -= i;
                ans++;
            }
        }
    cout << ans + (n > 1);
}
