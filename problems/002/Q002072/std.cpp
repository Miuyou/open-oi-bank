#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int n, a, m;
    scanf("%d%d%d", &n, &a, &m);
    long long even = 1 % m, odd = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long e;
        scanf("%lld", &e);
        int x = power(a, e, m);
        long long u = (even + x * odd) % m;
        odd = (odd + x * even) % m;
        even = u;
    }
    cout << odd;
}
