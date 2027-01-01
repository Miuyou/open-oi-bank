#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

bool vis[N];
set<pair<int, int>> s;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        if (x == y)
            continue;
        if (x > y)
            swap(x, y);
        s.insert({x, y});
        vis[x] = vis[y] = 1;
    }
    cout << m - s.size() << " " << count(vis + 1, vis + n + 1, false);
}
