#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, a, b;
};
int n, deg[N];
vector<edge> v[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, a, b;
        scanf("%d%d%d%d", &x, &y, &a, &b);
        v[x].push_back({y, a, b});
        v[y].push_back({x, b, a});
        deg[x]++;
        deg[y]++;
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (deg[i] == 1)
            q.push(i);
    long long sum = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        deg[x] = 0;
        for (auto e : v[x])
        {
            if (!deg[e.y])
                continue;
            sum += e.a;
            if (--deg[e.y] == 1)
                q.push(e.y);
        }
    }
    int s = 1;
    while (!deg[s])
        s++;
    long long cost1 = 0, cost2 = 0;
    int x = s, pre = 0;
    do
    {
        for (auto e : v[x])
        {
            if (!deg[e.y] || e.y == pre)
                continue;
            cost1 += e.a;
            cost2 += e.b;
            pre = x;
            x = e.y;
            break;
        }
    } while (x != s);
    cout << sum + min(cost1, cost2) << " " << (cost1 == cost2 ? 2 : 1);
}
