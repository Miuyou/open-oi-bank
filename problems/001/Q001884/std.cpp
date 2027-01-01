#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N], b[N], x[N];
vector<int> a[N];
int main()
{
    int n, q;
    long long k;
    cin >> n >> k >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &p[i]);
        x[i] = i;
    }
    while (k)
    {
        if (k & 1)
        {
            for (int i = 1; i <= n; ++i)
                x[i] = p[x[i]];
        }
        k >>= 1;
        for (int i = 1; i <= n; ++i)
            b[i] = p[p[i]];
        for (int i = 1; i <= n; ++i)
            p[i] = b[i];
    }
    for (int i = 1; i <= n; ++i)
        a[x[i]].push_back(i);
    while (q--)
    {
        int l, r, u;
        scanf("%d%d%d", &l, &r, &u);
        auto i = lower_bound(a[u].begin(), a[u].end(), l);
        auto j = upper_bound(a[u].begin(), a[u].end(), r);
        if (i == j)
            puts("0 -1");
        else
            printf("%d %d\n", int(j - i), *i);
    }
}
