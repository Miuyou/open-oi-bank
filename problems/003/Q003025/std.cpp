#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q, p;
    scanf("%d%d%d", &n, &q, &p);
    map<int, int> sum;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        long long e;
        scanf("%d%lld", &a, &e);
        int r = e % (p - 1);
        sum[r] = (sum[r] + a) % p;
    }
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        int r = (p - 1 - k % (p - 1)) % (p - 1);
        auto it = sum.find(r);
        printf("%d\n", it == sum.end() ? 0 : (p - it->second) % p);
    }
}
