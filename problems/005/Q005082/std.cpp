#include <bits/stdc++.h>
using namespace std;
pair<long long, int> a[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    sort(a + 1, a + n + 1);
    priority_queue<int> q;
    long long t = 0, s = 0, ans = 0;
    for (int i = 1; i <= n || !q.empty(); ++t)
    {
        if (q.empty())
            t = a[i].first;
        while (i <= n && a[i].first <= t)
        {
            s += a[i].second;
            q.push(a[i].second);
            ++i;
        }
        s -= q.top();
        q.pop();
        ans += s;
    }
    cout << ans;
}
