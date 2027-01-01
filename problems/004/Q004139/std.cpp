#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
vector<int> v[N];
int x[M], y[M], d[N], tag[N], tri[N];
long long sum[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        ++d[x[i]];
        ++d[y[i]];
    }
    for (int i = 1; i <= m; ++i)
    {
        int a = x[i], b = y[i];
        if (d[a] > d[b])
            swap(a, b);
        v[a].push_back(b);
        sum[a] += d[b];
        sum[b] += d[a];
    }
    for (int a = 1; a <= n; ++a)
    {
        for (int b : v[a])
            tag[b] = a;
        for (int b : v[a])
        {
            for (int c : v[b])
            {
                if (tag[c] != a)
                    continue;
                ++tri[a];
                ++tri[b];
                ++tri[c];
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        long long k = n - 1 - d[i];
        printf("%lld ", k * (k - 1) / 2 - m + sum[i] - tri[i]);
    }
}
