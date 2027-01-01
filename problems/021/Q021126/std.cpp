#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
int n, a[N], b[N];
using Item = pair<long long, long long>;
Item solve(int t)
{
    priority_queue<Item, vector<Item>, greater<Item>> q;
    for (int i = 1; i <= n; ++i)
        q.push({a[i] + 1LL * t * b[i], b[i]});
    long long x = 0, y = 0;
    while (q.size() > 1)
    {
        auto [u, v] = q.top();
        q.pop();
        auto [s, d] = q.top();
        q.pop();
        x += u + s;
        y += v + d;
        q.push({u + s, v + d});
    }
    return {x, y};
}
int main()
{
    int l = 0, r;
    cin >> n >> r;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    auto [x, y] = solve(0);
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (solve(mid).first == x + mid * y)
            l = mid;
        else
            r = mid - 1;
    }
    cout << l << "\n";
}
