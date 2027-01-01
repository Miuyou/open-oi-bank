#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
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
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        bool rev = l > r;
        if (rev)
            swap(l, r);
        long long x = s[r] - s[l - 1], y = t[r] - t[l - 1];
        printf("%lld\n", rev ? (r + 1) * x - y : y - (l - 1) * x);
    }
}
