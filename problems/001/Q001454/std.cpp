#include <bits/stdc++.h>
using namespace std;
int f[1000010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        long long k;
        scanf("%lld", &k);
        f[i] = (f[i - 1] + k) % i;
    }
    while (q--)
    {
        int p, s;
        scanf("%d%d", &p, &s);
        printf("%d\n", (s - 1 + f[p]) % p + 1);
    }
}
