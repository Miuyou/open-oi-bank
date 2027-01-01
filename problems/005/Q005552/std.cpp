#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

struct node
{
    int x;
    long long w;
    bool operator<(const node &b) const
    {
        return w > b.w;
    }
};
priority_queue<node> q;
int a[N];
long long s[N];
bool vis[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    read();
    for (int i = 1; i <= n; ++i)
    {
        for (int y : v[i])
            s[i] += a[y];
        q.push({i, s[i]});
    }
    long long ans = 0;
    while (!q.empty())
    {
        auto [x, w] = q.top();
        q.pop();
        if (vis[x] || w != s[x])
            continue;
        ans = max(ans, w);
        vis[x] = 1;
        for (int y : v[x])
            if (!vis[y])
            {
                s[y] -= a[x];
                q.push({y, s[y]});
            }
    }
    cout << ans;
}
