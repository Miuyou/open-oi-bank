#include <bits/stdc++.h>
using namespace std;
long long a;
long long get(long long p)
{
    if (p == 2)
        return 2;
    if (a % p == 0)
        return p % 4 == 1 ? 2 * p - 1 : 1;
    return p % 4 == 1 ? p - 1 : p + 1;
}
int main()
{
    long long m, ans = 1;
    cin >> m >> a;
    for (long long i = 2; i * i <= m; ++i)
        if (m % i == 0)
        {
            m /= i;
            ans *= get(i);
        }
    if (m > 1)
        ans *= get(m);
    cout << ans;
}
