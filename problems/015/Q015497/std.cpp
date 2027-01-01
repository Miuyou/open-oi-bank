#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], w[N];
long long d[N], up[N];
vector<int> son[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        if (p[i])
            son[p[i]].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int x = n; x >= 1; --x)
    {
        for (int y : son[x])
            d[x] = max(d[x], d[y]);
        d[x] += w[x];
    }
    long long ans = -1;
    int pos = 0;
    for (int x = 1; x <= n; ++x)
    {
        vector<pair<long long, int>> a;
        if (p[x])
            a.push_back({up[x], p[x]});
        for (int y : son[x])
            a.push_back({d[y], y});
        sort(a.rbegin(), a.rend());
        int m = a.size();
        if (m >= k)
        {
            long long v = w[x];
            for (int j = 0; j < k; ++j)
                v += a[j].first;
            if (!pos || v > ans)
            {
                ans = v;
                pos = x;
            }
        }
        for (int y : son[x])
        {
            int j = a[0].second == y ? 1 : 0;
            up[y] = w[x];
            if (j < m)
                up[y] += max(0LL, a[j].first);
        }
    }
    cout << ans << " " << pos;
}
