#include <bits/stdc++.h>
using namespace std;
struct node
{
    long long t;
    int id;
    bool operator<(const node &b) const
    {
        return t > b.t;
    }
};
priority_queue<node> q;
priority_queue<int, vector<int>, greater<int>> f;
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= k; ++i)
        f.push(i);
    long long now = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t, d;
        cin >> t >> d;
        t = max(t, now);
        if (f.empty())
            t = max(t, q.top().t);
        now = t;
        while (!q.empty() && q.top().t <= t)
        {
            f.push(q.top().id);
            q.pop();
        }
        int id = f.top();
        f.pop();
        q.push({t + d, id});
        ans = max(ans, t + d);
        printf("%d%c", id, i == n ? '\n' : ' ');
    }
    cout << ans;
}
