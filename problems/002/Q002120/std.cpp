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
        p[i] = x;
        if (i >= 3)
            p[i] ^= p[i - 2];
    }
    while (q--)
    {
        int l, r, ans = 0;
        scanf("%d%d", &l, &r);
        if ((l & 1) == (r & 1))
        {
            ans = p[r];
            if (l >= 3)
                ans ^= p[l - 2];
        }
        printf("%d\n", ans);
    }
}
