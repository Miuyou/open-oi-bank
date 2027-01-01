#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long x, k;
        scanf("%lld%lld", &x, &k);
        if (k == 1)
        {
            printf("%lld\n", x % 10);
            continue;
        }
        while (x && k > 1)
        {
            x /= 10;
            --k;
        }
        printf("%lld\n", x ? x % 10 : -1);
    }
}
