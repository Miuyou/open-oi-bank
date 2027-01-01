#include <bits/stdc++.h>
using namespace std;
int p[12], v[12], t;
map<int, int> cnt;
void dfs(int i, int k, int ways)
{
    if (i > t)
    {
        cnt[k] += ways;
        return;
    }
    int x = v[i] / p[i];
    dfs(i + 1, k * v[i], ways * x);
    dfs(i + 1, k * (v[i] - x), ways * (v[i] - x));
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int d = 2; d <= n / d; ++d)
    {
        if (n % d)
            continue;
        p[++t] = d;
        v[t] = 1;
        while (n % d == 0)
        {
            n /= d;
            v[t] *= d;
        }
    }
    if (n > 1)
    {
        p[++t] = n;
        v[t] = n;
    }
    dfs(1, 1, 1);
    while (q--)
    {
        int k;
        scanf("%d", &k);
        auto it = cnt.find(k);
        printf("%d\n", it == cnt.end() ? 0 : it->second);
    }
}
