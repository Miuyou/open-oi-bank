#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, c, w;
};
struct node
{
    int x, c;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<edge> v[N];
priority_queue<node> q;
int first[N];
bool done[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y, c, w;
        scanf("%d%d%d%d", &x, &y, &c, &w);
        v[x].push_back({y, c, w});
    }
    fill(first + 1, first + n + 1, -1);
    q.push({1, 0, 0});
    while (!q.empty())
    {
        node a = q.top();
        q.pop();
        int x = a.x;
        if (x == n)
        {
            cout << a.d;
            return 0;
        }
        if (done[x] || first[x] == a.c)
            continue;
        if (first[x] == -1)
        {
            first[x] = a.c;
            for (auto e : v[x])
                if (e.c != a.c)
                    q.push({e.y, e.c, a.d + e.w});
        }
        else
        {
            done[x] = 1;
            for (auto e : v[x])
                if (e.c == first[x])
                    q.push({e.y, e.c, a.d + e.w});
        }
    }
    cout << -1;
}
