#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, int> cnt;
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    int g = gcd(n, m);
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++cnt[{i % g, x}];
    }
    for (int j = 0; j < m; ++j)
    {
        int x;
        scanf("%d", &x);
        auto it = cnt.find({j % g, x});
        if (it != cnt.end())
            ans += it->second;
    }
    printf("%lld\n", ans);
}
