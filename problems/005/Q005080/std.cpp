#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<long long, long long> a[N];
long long u[N], v[N];
priority_queue<long long, vector<long long>, greater<long long>> q;
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    sort(a + 1, a + n + 1);
    int j = 1;
    for (int i = 1; i <= k; ++i)
        cin >> u[i] >> v[i];
    int i = 1, ans = 0;
    long long t = 0;
    while (i <= n || !q.empty())
    {
        if (q.empty())
            t = max(t, a[i].first);
        while (j <= k && u[j] <= t)
        {
            t = max(t, v[j] + 1);
            ++j;
        }
        while (i <= n && a[i].first <= t)
            q.push(a[i++].second);
        while (!q.empty() && q.top() < t)
            q.pop();
        if (!q.empty())
        {
            q.pop();
            ++ans;
            ++t;
        }
    }
    cout << ans;
}
