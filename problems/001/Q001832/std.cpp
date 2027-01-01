#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], p[N];
bool vis[N];
vector<int> v[N];
struct Node
{
    int x, w;
    bool operator<(const Node &b) const
    {
        return w < b.w;
    }
};
priority_queue<Node> q;
int main()
{
    int n, m, s;
    long long t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    vis[s] = true;
    q.push({s, a[s]});
    int k = 0, mn = a[s];
    while (!q.empty())
    {
        int x = q.top().x;
        q.pop();
        p[++k] = x;
        mn = min(mn, a[x]);
        if (t % k == 0 && t / k <= mn)
        {
            cout << k << "\n";
            for (int i = 1; i <= k; ++i)
                printf("%d%c", p[i], i == k ? '\n' : ' ');
            return 0;
        }
        for (int y : v[x])
        {
            if (vis[y])
                continue;
            vis[y] = true;
            q.push({y, a[y]});
        }
    }
    cout << "NO";
}
