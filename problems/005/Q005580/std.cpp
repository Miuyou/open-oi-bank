#include <bits/stdc++.h>
using namespace std;
const int N = 100010;

struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
int n, m;

int k, cnt[N];
vector<edge> v[N];
priority_queue<node> q;
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    q.push({1, 0});
    while (!q.empty())
    {
        auto [x, d] = q.top();
        q.pop();
        if (cnt[x] >= k)
            continue;
        ++cnt[x];
        if (x == n && cnt[x] == k)
        {
            cout << d;
            return 0;
        }
        for (auto [y, w] : v[x])
            if (cnt[y] < k)
                q.push({y, d + w});
    }
    puts("-1");
}
