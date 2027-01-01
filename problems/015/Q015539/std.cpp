#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int cnt[N], a[N];
map<pair<int, int>, int> edge;
int main()
{
    int n, q;
    cin >> n >> q;
    int prev = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
        if (prev)
            ++edge[{min(x, prev), max(x, prev)}];
        prev = x;
    }
    while (q--)
    {
        int k;
        cin >> k;
        int ans = 0;
        for (int i = 1; i <= k; ++i)
        {
            cin >> a[i];
            ans += cnt[a[i]];
        }
        sort(a + 1, a + k + 1);
        for (int i = 1; i <= k; ++i)
        {
            for (int j = i; j <= k; ++j)
            {
                auto it = edge.find({a[i], a[j]});
                if (it != edge.end())
                    ans -= it->second;
            }
        }
        cout << ans << "\n";
    }
}
