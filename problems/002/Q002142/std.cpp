#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    while (q--)
    {
        int k;
        scanf("%d", &k);
        long long l = n * (2 * k - 1) + k % 2, r = n * (2 * k + 1) - k % 2;
        l = (max(0LL, l) + 19999) / 20000;
        r = min(n, r / 20000);
        if (l > r)
            puts("-1");
        else
            printf("%lld %lld\n", l, r);
    }
}
