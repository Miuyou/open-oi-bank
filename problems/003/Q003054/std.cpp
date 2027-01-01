#include <bits/stdc++.h>
using namespace std;
int prefix(int x)
{
    if (x < 0)
        return 0;
    return x % 2 ? -(x + 1) / 2 : x / 2;
}
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d\n", (prefix(r) - prefix(l - 1) + p) % p);
    }
}
