#include <bits/stdc++.h>
using namespace std;
int p[200010];
pair<int, int> a[200010];
priority_queue<int> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d%d", &a[i].first, &a[i].second);
    sort(p + 1, p + n + 1);
    sort(a + 1, a + m + 1);
    int j = 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (j <= m && a[j].first <= p[i])
            q.push(a[j++].second);
        ans += p[i];
        if (!q.empty())
        {
            ans -= q.top();
            q.pop();
        }
    }
    cout << ans;
}
