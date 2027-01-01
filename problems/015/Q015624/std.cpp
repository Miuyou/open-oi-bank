#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
using State = pair<long long, int>;
int l[N], r[N], a[N];
long long d[N];
int main()
{
    int n;
    cin >> n;
    set<int> pos;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i] >> a[i];
        if (i > 1)
        {
            pos.insert(i);
            d[i] = -1;
        }
    }
    priority_queue<State, vector<State>, greater<State>> q;
    q.push({0, 1});
    while (!q.empty())
    {
        auto [t, u] = q.top();
        q.pop();
        auto it = pos.lower_bound(l[u]);
        while (it != pos.end() && *it <= r[u])
        {
            int v = *it;
            d[v] = t + a[v];
            q.push({d[v], v});
            it = pos.erase(it);
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << d[i] << " ";
}
