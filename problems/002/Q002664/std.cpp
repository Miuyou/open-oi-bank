#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, a = 0, b = 1;
        scanf("%lld", &n);
        int h = 0;
        while (b <= n)
        {
            long long c = a + b + 1;
            a = b;
            b = c;
            h++;
        }
        printf("%d %lld\n", h, a);
    }
}
