#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Job
{
    int a, d, p, g, id;
    bool operator<(const Job &b) const
    {
        return a < b.a;
    }
} a[N];
priority_queue<pair<long long, int>> q[2];
long long ans[N];
int d[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].a >> a[i].d >> a[i].p >> a[i].g;
        a[i].id = i;
        d[i] = a[i].d;
    }
    sort(a + 1, a + n + 1);
    int j = 1;
    long long t = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (q[0].empty() && q[1].empty())
            t = max(t, 1LL * a[j].a);
        while (j <= n && a[j].a <= t)
        {
            int g = a[j].g;
            q[g].push({a[j].p - g * a[j].a, -a[j].id});
            ++j;
        }
        int b = 0;
        if (q[0].empty())
            b = 1;
        else if (!q[1].empty())
        {
            auto x = q[1].top();
            x.first += t;
            if (x > q[0].top())
                b = 1;
        }
        int id = -q[b].top().second;
        q[b].pop();
        t += d[id];
        ans[id] = t;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
