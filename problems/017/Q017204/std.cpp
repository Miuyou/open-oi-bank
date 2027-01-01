#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], sz[N];
vector<int> v[N];
multiset<int> f[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int x = n; x >= 1; --x)
    {
        int h = 0;
        sz[x] = 1;
        for (int y : v[x])
        {
            sz[x] += sz[y];
            if (sz[y] > sz[h])
                h = y;
        }
        if (h)
            f[x].swap(f[h]);
        for (int y : v[x])
            if (y != h)
                f[x].merge(f[y]);
        f[x].insert(a[x]);
        while ((int)f[x].size() > b[x])
            f[x].erase(prev(f[x].end()));
    }
    if ((int)f[1].size() < k)
    {
        cout << -1;
        return 0;
    }
    long long ans = 0;
    auto it = f[1].begin();
    for (int i = 1; i <= k; ++i)
        ans += *it++;
    cout << ans;
}
