#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, d[N], t[N];
long long f[N];
vector<int> v[N];
queue<int> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> t[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    int cnt = 0;
    long long ans = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        cnt++;
        f[x] += t[x];
        ans = max(ans, f[x]);
        for (int y : v[x])
        {
            f[y] = max(f[y], f[x]);
            if (!--d[y])
                q.push(y);
        }
    }
    cout << (cnt == n ? ans : -1);
}
