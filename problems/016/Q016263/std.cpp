#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N], l[N], r[N], w[N];
vector<int> a[N];
using node = pair<int, int>;
priority_queue<node, vector<node>, greater<node>> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int j = 1; j <= m; ++j)
        cin >> c[j];
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i] >> w[i];
        a[l[i]].push_back(i);
    }
    long long ans = 0;
    for (int j = 1; j <= m; ++j)
    {
        for (int i : a[j])
            q.push({r[i], i});
        if (!q.empty() && q.top().first < j)
        {
            cout << -1;
            return 0;
        }
        while (c[j] && !q.empty())
        {
            int i = q.top().second;
            int x = min(w[i], c[j]);
            ans += 1LL * x * (j - l[i]);
            w[i] -= x;
            c[j] -= x;
            if (!w[i])
                q.pop();
        }
    }
    cout << (q.empty() ? ans : -1);
}
