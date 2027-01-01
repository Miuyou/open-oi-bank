#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool gone[N];
int cnt[N];
long long sum[N];
int main()
{
    int n, q;
    cin >> n >> q;
    cnt[0] = n;
    sum[0] = 1LL * n * (n + 1) / 2;
    for (int p = 1; p <= n; ++p)
    {
        cnt[p] = cnt[p - 1];
        sum[p] = sum[p - 1];
        if (p == 1 || gone[p])
            continue;
        for (int x = p; x <= n; x += p)
        {
            if (gone[x])
                continue;
            gone[x] = true;
            --cnt[p];
            sum[p] -= x;
        }
    }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        printf("%d %lld\n", cnt[k], sum[k]);
    }
}
