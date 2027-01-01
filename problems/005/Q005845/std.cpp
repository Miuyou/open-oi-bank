#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long k, n;
    cin >> k >> n;
    long long t = k * (k + 1) / 2, ans = -1;
    for (long long i = 1; i * i <= n; ++i)
        if (n % i == 0)
        {
            if (i >= t)
                ans = max(ans, n / i);
            if (n / i >= t)
                ans = max(ans, i);
        }
    cout << ans;
}
