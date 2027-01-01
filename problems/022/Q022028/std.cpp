#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int t[N], r[N], b[N];
priority_queue<int> heap[N];
int top(int u, int x)
{
    auto &s = heap[u];
    while (!s.empty() && r[s.top()] < x)
        s.pop();
    return s.empty() ? 0 : s.top();
}
vector<int> eventAt[N];
int cur[N], st[N];
long long cnt[N];
int main()
{
    int g, m, n;
    cin >> g >> m >> n;
    b[0] = 64;
    for (int i = 1; i <= n; ++i)
    {
        int l;
        cin >> t[i] >> l >> r[i] >> b[i];
        eventAt[l].push_back(i);
        eventAt[r[i] + 1].push_back(-i);
    }
    int h = 0;
    for (int x = 1; x <= m + 1; ++x)
    {
        for (int z : eventAt[x])
        {
            int u = t[abs(z)];
            if (z > 0)
                heap[u].push(z);
            if (!u)
                continue;
            if (cur[u])
            {
                cnt[cur[u]] += x - st[u];
                --h;
            }
            cur[u] = top(u, x);
            st[u] = x;
            if (cur[u])
                ++h;
        }
        if (x <= m)
            cnt[top(0, x)] += g - h;
    }
    long long sum = 0;
    for (int i = 0; i <= n; ++i)
        sum += cnt[i] * b[i];
    cout << sum << "\n";
    for (int i = 0; i <= n; ++i)
    {
        if (i)
            cout << " ";
        cout << cnt[i];
    }
}
