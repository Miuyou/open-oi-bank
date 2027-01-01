#include <bits/stdc++.h>
using namespace std;
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        printf("%d\n", k % (p - 1) ? 0 : p - 1);
    }
}
