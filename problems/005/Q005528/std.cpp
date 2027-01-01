#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

int d[N];
vector<int> v[N];
queue<int> q;
int a[N], f[N][11];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        ++d[y];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    int ans = 0, cnt = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        cnt++;
        ++f[x][a[x]];
        ans = max(ans, f[x][a[x]]);
        for (int y : v[x])
        {
            for (int k = 1; k <= 10; ++k)
                f[y][k] = max(f[y][k], f[x][k]);
            if (!--d[y])
                q.push(y);
        }
    }
    cout << (cnt == n ? ans : -1);
}
