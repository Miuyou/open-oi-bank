#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, sum = 0;
    cin >> n;
    for (long long d = 1; d <= n / d; ++d)
    {
        if (n % d)
            continue;
        sum += d;
        if (n / d != d)
            sum += n / d;
    }
    sum -= n;
    cout << sum << ' ' << (sum < n ? -1 : sum == n ? 0
                                                   : 1);
}
