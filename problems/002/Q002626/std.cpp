#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    while (q--)
    {
        long long p;
        scanf("%lld", &p);
        int d = 0;
        for (long long i = p; i > 1; i /= 2)
            d++;
        long long l = p, r = p, s = 0;
        while (l <= n)
        {
            r = min(r, n);
            s += r - l + 1;
            l *= 2;
            r = r * 2 + 1;
        }
        printf("%d %lld %lld\n", d + 1, n - s + 1, n - s + 1 - d);
    }
}
