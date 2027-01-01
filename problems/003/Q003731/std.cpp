#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
const int inf = 1000000000;
int n, m, lc[N], rc[N], d[N];
vector<int> v[N], rev[N];
bool done[N], used[N];
int layer()
{
    fill(d + 1, d + n + 1, inf);
    queue<int> q;
    for (int y = 1; y <= m; ++y)
    {
        if (rc[y])
            continue;
        for (int x : rev[y])
        {
            if (d[x] != inf)
                continue;
            d[x] = 1;
            q.push(x);
        }
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        if (!lc[x])
            continue;
        for (int z : rev[lc[x]])
        {
            if (d[z] != inf)
                continue;
            d[z] = d[x] + 1;
            q.push(z);
        }
    }
    int best = inf;
    for (int i = 1; i <= n; ++i)
    {
        if (!lc[i])
            best = min(best, d[i]);
    }
    return best;
}
bool pick(int x)
{
    if (done[x])
        return false;
    done[x] = true;
    for (int y : v[x])
    {
        if (used[y])
            continue;
        int z = rc[y];
        if (!z && d[x] != 1)
            continue;
        if (z && (d[z] + 1 != d[x] || !pick(z)))
            continue;
        lc[x] = y;
        rc[y] = x;
        used[y] = true;
        return true;
    }
    return false;
}
struct phase
{
    int len, cnt;
};
int main()
{
    int k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        rev[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
        sort(v[i].begin(), v[i].end());
    vector<phase> ans;
    int total = 0;
    while (true)
    {
        int length = layer();
        if (length == inf)
            break;
        fill(done + 1, done + n + 1, false);
        fill(used + 1, used + m + 1, false);
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (!lc[i] && d[i] == length && pick(i))
                cnt++;
        }
        total += cnt;
        ans.push_back({2 * length - 1, cnt});
    }
    cout << total << " " << ans.size() << "\n";
    for (auto p : ans)
        cout << p.len << " " << p.cnt << "\n";
}
