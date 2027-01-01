#include <bits/stdc++.h>
using namespace std;
long long countP(long long n, int p)
{
    long long ans = 0;
    while (n)
    {
        n /= p;
        ans += n;
    }
    return ans;
}
long long solve(long long n, long long k, int p, int e)
{
    return (countP(n, p) - countP(k, p) - countP(n - k, p)) / e;
}
int main()
{
    long long n, k;
    int b;
    cin >> n >> k >> b;
    long long ans = n;
    for (int p = 2; p <= b / p; ++p)
    {
        if (b % p)
            continue;
        int e = 0;
        while (b % p == 0)
        {
            ++e;
            b /= p;
        }
        ans = min(ans, solve(n, k, p, e));
    }
    if (b > 1)
        ans = min(ans, solve(n, k, b, 1));
    cout << ans;
}
