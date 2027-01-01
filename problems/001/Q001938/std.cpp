#include <bits/stdc++.h>
using namespace std;
long long k, a, b, ans, ways = 1;
void add(int e)
{
    long long r = e % k;
    if (!r)
        return;
    long long x = r * b, y = (k - r) * a;
    ans += min(x, y);
    if (x == y)
        ways *= 2;
}
int main()
{
    long long n;
    cin >> n >> k >> a >> b;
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
        add(e);
    }
    if (n > 1)
        add(1);
    cout << ans << ' ' << ways;
}
