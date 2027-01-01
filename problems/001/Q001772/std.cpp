#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> a[N];
int p[N], k[N];
int main()
{
    int n, mx = 0;
    cin >> n;
    priority_queue<pair<int, int>> q;
    for (int i = 1; i <= n; ++i)
    {
        int m;
        scanf("%d%d", &m, &k[i]);
        a[i].resize(m);
        for (int j = 0; j < m; ++j)
            scanf("%d", &a[i][j]);
        mx = max(mx, a[i][k[i] - 1]);
        q.push({-a[i][0], i});
    }
    int l = 0, r = INT_MAX;
    while (true)
    {
        int x = -q.top().first, i = q.top().second;
        q.pop();
        if (mx - x < r - l)
        {
            l = x;
            r = mx;
        }
        p[i]++;
        if (p[i] + k[i] > (int)a[i].size())
            break;
        mx = max(mx, a[i][p[i] + k[i] - 1]);
        q.push({-a[i][p[i]], i});
    }
    cout << l << " " << r;
}
