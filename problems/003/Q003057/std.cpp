#include <bits/stdc++.h>
using namespace std;
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        long long k, h;
        scanf("%lld%lld", &k, &h);
        int v = (h % 2 + k % 2 * ((p + 1) / 2 % 2)) % 2;
        printf("%d\n", v ? p - 1 : 1);
    }
}
