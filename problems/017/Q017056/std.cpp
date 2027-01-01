#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N];
long long f[N];
struct board
{
    int l;
    long long c;
    bool operator<(const board &b) const { return c > b.c; }
};
vector<board> v[N];
priority_queue<board> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= m; ++i)
    {
        int l, r, c;
        cin >> l >> r >> c;
        v[r].push_back({l, c});
    }
    for (int i = n; i >= 1; --i)
    {
        for (auto b : v[i])
            q.push({b.l, b.c + f[i + 1]});
        while (!q.empty() && q.top().l > i)
            q.pop();
        f[i] = f[i + 1] + p[i];
        if (!q.empty())
            f[i] = min(f[i], q.top().c);
    }
    cout << f[1];
}
