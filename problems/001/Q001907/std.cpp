#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        if (x < y)
            swap(x, y);
        long long cnt = 0, sum = 0;
        while (y)
        {
            cnt += x / y;
            sum += x / y * y;
            x %= y;
            swap(x, y);
        }
        printf("%lld %lld\n", cnt, 4 * sum);
    }
}
