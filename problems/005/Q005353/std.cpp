#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, x[N], y[N], d[N], dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
map<pair<int, int>, int> id;
queue<int> q;
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i];
        id[{x[i], y[i]}] = i;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < 4; ++j)
        {
            if (!id.count({x[i] + dx[j], y[i] + dy[j]}))
            {
                d[i] = 1;
                q.push(i);
                break;
            }
        }
    while (!q.empty())
    {
        int i = q.front();
        q.pop();
        for (int j = 0; j < 4; ++j)
        {
            auto p = id.find({x[i] + dx[j], y[i] + dy[j]});
            if (p == id.end())
                continue;
            int k = p->second;
            if (!d[k])
            {
                d[k] = d[i] + 1;
                q.push(k);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", d[i]);
}
