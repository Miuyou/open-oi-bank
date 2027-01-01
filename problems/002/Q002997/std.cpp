#include <bits/stdc++.h>
using namespace std;
int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long n, x = 1;
        scanf("%lld", &n);
        for (int v : p)
        {
            if (x > n / v)
                break;
            x *= v;
        }
        printf("%lld %lld\n", x, n / x);
    }
}
