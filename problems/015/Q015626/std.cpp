#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
using State = pair<long long, int>;
int u[N], w[N], rem[N];
long long d[N];
vector<int> from[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int a, b;
        cin >> u[i] >> a >> b >> w[i];
        from[a].push_back(i);
        from[b].push_back(i);
        rem[i] = 2;
    }
    fill(d + 1, d + n, inf);
    priority_queue<State, vector<State>, greater<State>> q;
    q.push({0, n});
    while (!q.empty())
    {
        auto [t, x] = q.top();
        q.pop();
        if (t != d[x])
            continue;
        for (int i : from[x])
        {
            if (--rem[i])
                continue;
            if (t + w[i] < d[u[i]])
            {
                d[u[i]] = t + w[i];
                q.push({d[u[i]], u[i]});
            }
        }
    }
    cout << (d[1] == inf ? -1 : d[1]);
}
