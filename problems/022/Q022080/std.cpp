#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int p[N], d[N], low[N], high[N];
vector<pair<int, int>> add[N];
int main()
{
    int n, m;
    string s;
    cin >> n >> m >> s;
    fill(low, low + m + 1, n + 1);
    for (int i = 2; i <= m; ++i)
    {
        int l, r, t;
        cin >> p[i] >> l >> r >> t;
        d[i] = d[p[i]] + r - l + 1;
        if (t)
            low[i] = high[i] = t;
    }
    for (int i = m; i >= 2; --i)
    {
        int f = p[i];
        low[f] = min(low[f], low[i]);
        high[f] = max(high[f], high[i]);
    }
    for (int i = 1; i <= m; ++i)
    {
        if (low[i] < high[i])
            add[low[i]].push_back({d[i], high[i] - 1});
    }
    priority_queue<pair<int, int>> q;
    for (int i = 1; i < n; ++i)
    {
        for (auto t : add[i])
            q.push(t);
        while (q.top().second < i)
            q.pop();
        cout << q.top().first << (i == n - 1 ? '\n' : ' ');
    }
}
