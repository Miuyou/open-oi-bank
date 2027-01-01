#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long s[N], t[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i] = s[i - 1] + x;
        t[i] = t[i - 1] + 1LL * i * x;
    }
    long long z = 0;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int l = (x + z) % n + 1, r = (y + z) % n + 1;
        if (l > r)
            swap(l, r);
        z = 2 * (t[r] - t[l - 1]) - (l + r) * (s[r] - s[l - 1]);
        printf("%lld\n", z);
    }
}
