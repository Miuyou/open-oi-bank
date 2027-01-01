#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int d[N];
vector<pair<int, int>> a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &d[i]);
    for (int i = 1; i <= m; ++i)
    {
        int l, r, c;
        scanf("%d%d%d", &l, &r, &c);
        a[l].push_back({-r, c});
    }
    priority_queue<pair<int, int>> q;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (auto x : a[i])
            q.push(x);
        while (!q.empty() && -q.top().first < i)
            q.pop();
        while (d[i] && !q.empty())
        {
            auto x = q.top();
            q.pop();
            int v = min(d[i], x.second);
            ans += v;
            d[i] -= v;
            x.second -= v;
            if (x.second)
                q.push(x);
        }
    }
    cout << ans;
}
