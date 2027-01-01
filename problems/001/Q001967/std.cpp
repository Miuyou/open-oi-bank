#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int cnt[N], lo[N], hi[N];
int main()
{
    int n, b, q;
    cin >> n >> b >> q;
    sieve(b);
    for (int p = 2; p <= b; ++p)
    {
        if (bad[p])
            continue;
        int k = 0;
        for (int x = n / p; x; x /= p)
            k += x;
        if (!cnt[k])
            lo[k] = p;
        ++cnt[k];
        hi[k] = p;
    }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        if (k > n)
            puts("0 0 0");
        else
            printf("%d %d %d\n", cnt[k], lo[k], hi[k]);
    }
}
