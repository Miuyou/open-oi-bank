#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m, s, q;
    cin >> m >> s >> q;
    while (q--)
    {
        long long d;
        scanf("%lld", &d);
        long long z = s - 1 + d, c = z / m, r = z % m;
        if (r < 0)
        {
            r += m;
            --c;
        }
        s = r + 1;
        printf("%d %lld\n", s, c);
    }
}
