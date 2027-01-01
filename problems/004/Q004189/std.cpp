#include <bits/stdc++.h>
using namespace std;
long long f[5010];
void advance_row(int n, int m)
{
    for (int j = n; j >= 1; --j)
        f[j] = (f[j - 1] + j * f[j]) % m;
    f[0] = 0;
}
long long s[5010];
int main()
{
    int n, k, q, m;
    cin >> n >> k >> q >> m;
    f[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        advance_row(i, m);
        s[i] = f[k];
    }
    for (int i = 1; i <= n; ++i)
        s[i] = (s[i - 1] + f[i] * s[i]) % m;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld\n", (s[r] - s[l - 1] + m) % m);
    }
}
