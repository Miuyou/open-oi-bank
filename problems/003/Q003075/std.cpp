#include <bits/stdc++.h>
using namespace std;
long long solve(long long n, long long l, long long k)
{
    int cnt = __builtin_popcountll(n), left = cnt;
    long long id = k - 1;
    for (int i = 59; i >= 0; --i)
    {
        if (n >> i & 1)
            --left;
        if (l >> i & 1)
        {
            id += 1LL << left;
            if (!(n >> i & 1))
                break;
        }
    }
    if (id >= (1LL << cnt))
        return -1;
    long long x = 0;
    for (int i = 0; i < 60; ++i)
        if (n >> i & 1)
        {
            if (id & 1)
                x |= 1LL << i;
            id >>= 1;
        }
    return x;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, l, k;
        scanf("%lld%lld%lld", &n, &l, &k);
        printf("%lld\n", solve(n, l, k));
    }
}
