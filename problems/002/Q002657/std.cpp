#include <bits/stdc++.h>
using namespace std;
const int N = 1800 + 10;
int a[N], d[N], ans[N];
vector<int> v[N];
int main()
{
    int m, n = 0;
    cin >> m;
    for (int i = 0; i < m; ++i)
        cin >> a[i];
    for (int i = 0; i < m; ++i)
    {
        if (a[i] < 0)
            continue;
        n++;
        for (int j = a[i] % m; j != i; j = (j + 1) % m)
        {
            if (a[j] < 0)
            {
                puts("-1");
                return 0;
            }
            v[j].push_back(i);
            d[i]++;
        }
    }
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    for (int i = 0; i < m; ++i)
        if (a[i] >= 0 && !d[i])
            q.push({a[i], i});
    int cnt = 0;
    while (!q.empty())
    {
        int x = q.top().second;
        q.pop();
        ans[++cnt] = a[x];
        for (int y : v[x])
            if (!--d[y])
                q.push({a[y], y});
    }
    if (cnt < n)
        puts("-1");
    else
        for (int i = 1; i <= n; ++i)
            cout << ans[i] << " ";
}
