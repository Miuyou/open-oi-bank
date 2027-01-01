#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int to, w;
};
vector<edge> e[N];
long long s[N];
map<long long, int> cnt;
void del(long long x)
{
    if (!--cnt[x])
        cnt.erase(x);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
        s[u] += w;
        s[v] += w;
    }
    for (int i = 1; i <= n; ++i)
        ++cnt[s[i]];
    for (int x = 1; x <= n; ++x)
    {
        del(s[x]);
        for (auto [y, w] : e[x])
        {
            del(s[y]);
            ++cnt[s[y] - w];
        }
        auto [mx, num] = *cnt.rbegin();
        cout << mx << " " << num << "\n";
        for (auto [y, w] : e[x])
        {
            del(s[y] - w);
            ++cnt[s[y]];
        }
        ++cnt[s[x]];
    }
}
