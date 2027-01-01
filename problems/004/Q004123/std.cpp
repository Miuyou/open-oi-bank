#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> a[N];
long long cost[N];
int w[N];
char s[N];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &w[i]);
        if (s[i] == '1')
            a[i].push_back(i);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (s[x] == '1')
            a[y].push_back(x);
        if (s[y] == '1')
            a[x].push_back(y);
    }
    long long low = 1LL << 60;
    for (int i = 1; i <= n; ++i)
    {
        for (int x : a[i])
            cost[i] += w[x];
        low = min(low, cost[i]);
    }
    set<vector<int>> seen;
    for (int i = 1; i <= n; ++i)
    {
        if (cost[i] != low)
            continue;
        sort(a[i].begin(), a[i].end());
        seen.insert(a[i]);
    }
    cout << low << " " << seen.size();
}
