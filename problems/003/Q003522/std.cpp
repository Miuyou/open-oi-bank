#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
using que = deque<pair<int, long long>>;
que col[855];
long long get(que &q, int low)
{
    while (!q.empty() && q.front().first < low)
        q.pop_front();
    return q.empty() ? inf : q.front().second;
}
void add(que &q, int i, long long v)
{
    while (!q.empty() && q.back().second >= v)
        q.pop_back();
    q.push_back({i, v});
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    long long f = inf;
    for (int i = 1; i <= n; ++i)
    {
        que row;
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            f = inf;
            if (x == -1)
            {
                row.clear();
                col[j].clear();
                continue;
            }
            f = min(get(row, j - k), get(col[j], i - k));
            if (i == 1 && j == 1)
                f = 0;
            if (f == inf)
                continue;
            f += x;
            add(row, j, f);
            add(col[j], i, f);
        }
    }
    if (f == inf)
        cout << -1;
    else
        cout << f;
}
