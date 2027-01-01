#include <bits/stdc++.h>
using namespace std;
long long zeros(long long n)
{
    long long z = 0;
    while (n)
    {
        n /= 5;
        z += n;
    }
    return z;
}
long long first(long long l, long long r, long long k)
{
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (zeros(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    return l;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r, k;
        scanf("%lld%lld%lld", &l, &r, &k);
        long long a = first(l, r + 1, k), b = first(l, r + 1, k + 1);
        printf("%lld %lld\n", b - a, a == b ? -1 : a);
    }
}
