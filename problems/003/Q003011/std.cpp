#include <bits/stdc++.h>
using namespace std;
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        int x, c;
        long long k;
        scanf("%d%d%lld", &x, &c, &k);
        long long ans = (x + k % p * c) % p;
        printf("%lld\n", (ans + p) % p);
    }
}
