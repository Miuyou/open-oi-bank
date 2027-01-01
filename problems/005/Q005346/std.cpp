#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, k, d[N];
vector<int> v[N];
queue<int> q;
int main()
{
    cin >> n >> m >> k;
    memset(d, -1, sizeof(d));
    for (int i = 1; i <= k; ++i)
    {
        int x;
        cin >> x;
        d[x] = 0;
        q.push(x);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
            if (d[y] < 0)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
    }
    int t = *max_element(d + 1, d + n + 1);
    cout << count(d + 1, d + n + 1, -1) << " " << t << " " << count(d + 1, d + n + 1, t);
}
