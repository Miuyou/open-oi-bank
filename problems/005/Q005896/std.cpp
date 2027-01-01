#include <bits/stdc++.h>
using namespace std;
long long k, ans = 1;
int main()
{
    cin >> k;
    for (long long p = 2; p * p <= k; ++p)
        if (k % p == 0)
        {
            int cnt = 0;
            while (k % p == 0)
            {
                ++cnt;
                k /= p;
            }
            long long x = 0;
            while (cnt > 0)
            {
                x += p;
                for (long long y = x; y % p == 0; y /= p)
                    --cnt;
            }
            ans = max(ans, x);
        }
    cout << max(ans, k);
}
