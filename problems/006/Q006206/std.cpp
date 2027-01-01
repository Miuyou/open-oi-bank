#include <bits/stdc++.h>
using namespace std;
int get(long long x, long long m)
{
    int t = 1;
    x %= m;
    while (x)
    {
        while (x % 2 == 0)
        {
            x /= 2;
            if (m % 8 == 3 || m % 8 == 5)
                t = -t;
        }
        if (x % 4 == 3 && m % 4 == 3)
            t = -t;
        swap(x, m);
        x %= m;
    }
    return m == 1 ? t : 0;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long x, m;
        scanf("%lld%lld", &x, &m);
        printf("%d\n", get(x, m));
    }
}
