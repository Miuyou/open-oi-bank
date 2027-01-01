#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long x, last = -1;
        int k;
        scanf("%lld%d", &x, &k);
        while (x && k)
        {
            long long y = x & (x - 1);
            last = x - y;
            x = y;
            k--;
        }
        printf("%lld %lld\n", k ? -1LL : last, x);
    }
}
