#include <bits/stdc++.h>
using namespace std;
int p[500010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &p[i]);
        p[i] ^= p[i - 1];
    }
    while (q--)
    {
        int l, r, x;
        scanf("%d%d%d", &l, &r, &x);
        int ans = p[n] ^ p[r] ^ p[l - 1];
        if ((r - l + 1) & 1)
            ans ^= x;
        printf("%d\n", ans);
    }
}
