#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int d[N], cnt[N];
int main()
{
    int n, k;
    cin >> n >> k;
    priority_queue<pair<long long, int>> q;
    for (int i = 1; i <= n; ++i)
    {
        long long s;
        scanf("%lld%d%d", &s, &d[i], &cnt[i]);
        if (!d[i])
            cnt[i] = 1;
        q.push({-s, i});
    }
    int ans = 0;
    long long first = -1;
    while (!q.empty())
    {
        long long t = -q.top().first;
        int sum = 0;
        while (!q.empty() && -q.top().first == t)
        {
            int i = q.top().second;
            q.pop();
            sum++;
            if (--cnt[i])
                q.push({-t - d[i], i});
        }
        if (sum >= k)
        {
            if (!ans)
                first = t;
            ans++;
        }
    }
    cout << ans << " " << first;
}
