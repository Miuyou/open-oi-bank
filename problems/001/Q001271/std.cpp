#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long k, p = 1;
        scanf("%lld", &k);
        --k;
        int d = 1;
        while (k / d >= 9 * p)
        {
            k -= 9 * p * d;
            p *= 10;
            ++d;
        }
        long long n = p + k / d, x = n;
        for (int i = k % d + 1; i < d; ++i)
            x /= 10;
        printf("%lld %lld\n", n, x % 10);
    }
}
