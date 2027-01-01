#include <bits/stdc++.h>
using namespace std;
int p[500010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p[i] = p[i - 1] ^ x;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int x = p[r] ^ p[l - 1];
        printf("%d %d\n", x, p[n] ^ x);
    }
}
