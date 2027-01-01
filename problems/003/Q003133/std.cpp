#include <bits/stdc++.h>
using namespace std;
map<pair<vector<int>, int>, int> mp;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int u = 1; u <= n; ++u)
    {
        vector<int> a(m), p(m), v(m);
        for (int &x : a)
            scanf("%d", &x);
        iota(p.begin(), p.end(), 0);
        sort(p.begin(), p.end(), [&](int i, int j)
             { return a[i] < a[j]; });
        int d = 0;
        for (int i = 0; i < m; ++i)
            if (!v[i])
            {
                int t = 0;
                for (int j = i; !v[j]; j = p[j])
                    v[j] = 1, ++t;
                d ^= (t - 1) & 1;
            }
        sort(a.begin(), a.end());
        if (adjacent_find(a.begin(), a.end()) != a.end())
            d = 0;
        printf("%d\n", mp.emplace(make_pair(a, d), u).first->second);
    }
}
