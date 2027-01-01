#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int t[N], d[N];
long long due[N];
struct node
{
    int x;
    bool operator<(const node &b) const
    {
        return due[x] < due[b.x];
    }
};
priority_queue<node> q;
int main()
{
    int n, m, cnt = 0;
    long long s = 0, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%lld", &t[i], &due[i]);
        s += t[i];
    }
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[y].push_back(x);
        d[x]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push({i});
    while (!q.empty())
    {
        int x = q.top().x;
        q.pop();
        cnt++;
        ans = max(ans, s - due[x]);
        s -= t[x];
        for (auto y : v[x])
            if (!--d[y])
                q.push({y});
    }
    cout << (cnt == n ? ans : -1);
}
