#include <bits/stdc++.h>
using namespace std;
const int N = 1000005, Q = 200005;
int phi[N];
void sieve(int n)
{
    for (int i = 1; i <= n; ++i)
        phi[i] = i;
    for (int i = 2; i <= n; ++i)
        if (phi[i] == i)
            for (int j = i; j <= n; j += i)
                phi[j] -= phi[j] / i;
}
int f[N], l[Q], r[Q], k[Q];
vector<int> pos[41];
int main()
{
    int q, v = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d%d", &l[i], &r[i], &k[i]);
        v = max(v, r[i]);
    }
    sieve(v);
    pos[0].push_back(1);
    for (int i = 2; i <= v; ++i)
    {
        f[i] = f[phi[i]] + 1;
        pos[f[i]].push_back(i);
    }
    for (int i = 1; i <= q; ++i)
    {
        if (k[i] > 40)
        {
            puts("0");
            continue;
        }
        const auto &a = pos[k[i]];
        int ans = upper_bound(a.begin(), a.end(), r[i]) - lower_bound(a.begin(), a.end(), l[i]);
        printf("%d\n", ans);
    }
}
