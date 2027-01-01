#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
long long d[N];
int x[M], y[M], w[M];
vector<int> v[N];
map<long long, int> cnt;
void eraseone(long long a)
{
    if (!--cnt[a])
        cnt.erase(a);
}
struct Best
{
    long long val = -1, ways = 0;
    void update(long long z, long long k)
    {
        if (z > val)
        {
            val = z;
            ways = k;
        }
        else if (z == val)
            ways += k;
    }
};
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &x[i], &y[i], &w[i]);
        v[x[i]].push_back(y[i]);
        v[y[i]].push_back(x[i]);
        d[x[i]] += w[i];
        d[y[i]] += w[i];
    }
    Best a, b;
    for (int i = 1; i <= m; ++i)
        a.update(d[x[i]] + d[y[i]] - w[i], 1);
    for (int i = 1; i <= n; ++i)
        ++cnt[d[i]];
    for (int i = 1; i <= n; ++i)
    {
        eraseone(d[i]);
        for (int j : v[i])
            eraseone(d[j]);
        if (!cnt.empty())
        {
            auto it = cnt.rbegin();
            b.update(d[i] + it->first, it->second);
        }
        ++cnt[d[i]];
        for (int j : v[i])
            ++cnt[d[j]];
    }
    a.update(b.val, b.ways / 2);
    cout << a.val << " " << a.ways;
}
