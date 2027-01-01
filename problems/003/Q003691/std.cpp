#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct rule
{
    int x, y;
};
int c[N];
vector<int> v[N];
vector<rule> ban;
queue<int> q;
bool on[N];
void start(int x)
{
    if (on[x])
        return;
    on[x] = true;
    q.push(x);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &c[i]);
    for (int i = 1; i <= m; ++i)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 3)
            start(x);
        else
        {
            scanf("%d", &y);
            if (op == 1)
                v[x].push_back(y);
            else
                ban.push_back({x, y});
        }
    }
    long long ans = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        ans += c[x];
        for (int y : v[x])
            start(y);
    }
    for (auto e : ban)
    {
        if (on[e.x] && on[e.y])
        {
            cout << -1;
            return 0;
        }
    }
    cout << ans;
}
