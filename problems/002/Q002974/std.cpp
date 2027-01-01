#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
map<int, int> cnt;
int f[N];
int main()
{
    int n, m, k, q;
    scanf("%d%d%d%d", &n, &m, &k, &q);
    int g = gcd(n, m);
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        ++cnt[((x - y) % g + g) % g];
    }
    f[0] = g - cnt.size();
    for (auto [r, v] : cnt)
        ++f[v];
    while (q--)
    {
        int c;
        scanf("%d", &c);
        printf("%lld\n", 1LL * n * (m / g) * f[c]);
    }
}
