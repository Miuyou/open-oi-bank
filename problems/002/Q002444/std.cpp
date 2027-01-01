#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int ord[N], best[N], mark[N], ans[N];
vector<int> dirs[N];
vector<pair<int, int>> ask[N];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d;
        ord[d] = i;
    }
    for (int d = 1; d <= n; ++d)
    {
        int k;
        cin >> k;
        while (k--)
        {
            int x;
            cin >> x;
            dirs[x].push_back(d);
            if (!best[x] || ord[d] < ord[best[x]])
                best[x] = d;
        }
    }
    for (int i = 1; i <= q; ++i)
    {
        char c;
        int d, x;
        cin >> c >> d >> x;
        if (c == 'A')
            ans[i] = best[x];
        else
            ask[x].push_back({d, i});
    }
    for (int x = 1; x <= m; ++x)
    {
        for (int d : dirs[x])
            mark[d] = x;
        for (auto [d, i] : ask[x])
            ans[i] = mark[d] == x ? d : best[x];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
