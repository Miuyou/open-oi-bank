#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int k, sum = 0, best = 0;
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
        sum += e;
        best = max(best, e);
    }
    if (n > 1)
    {
        ++sum;
        best = max(best, 1);
    }
    cout << max(best, (sum + k - 1) / k);
}
