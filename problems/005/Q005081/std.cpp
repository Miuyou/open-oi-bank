#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct job
{
    int s, t, p, id;
    bool operator<(const job &a) const
    {
        if (p != a.p)
            return p < a.p;
        return id > a.id;
    }
} a[N];
bool cmp(job x, job y)
{
    return x.s < y.s;
}
priority_queue<job> q;
long long ans[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].s >> a[i].t >> a[i].p;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    int i = 1;
    long long t = 0;
    while (i <= n || !q.empty())
    {
        if (q.empty())
            t = max(t, 1LL * a[i].s);
        while (i <= n && a[i].s <= t)
            q.push(a[i++]);
        job x = q.top();
        q.pop();
        if (i <= n && t + x.t > a[i].s)
        {
            x.t -= a[i].s - t;
            t = a[i].s;
            q.push(x);
        }
        else
        {
            t += x.t;
            ans[x.id] = t;
        }
    }
    for (int j = 1; j <= n; ++j)
        cout << ans[j] << (j == n ? '\n' : ' ');
}
