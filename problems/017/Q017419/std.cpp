#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
struct block
{
    int len;
    long long sum, v;
    bool operator<(const block &b) const
    {
        return sum * b.len > b.sum * len;
    }
};
vector<block> f[N];
vector<int> e[N];
int w[N];
block join(block a, block b)
{
    return {a.len + b.len, a.sum + b.sum, a.v + b.v + a.len * b.sum};
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p >> w[i];
        if (p)
            e[p].push_back(i);
    }
    for (int i = n; i >= 1; --i)
    {
        vector<block> a;
        for (int y : e[i])
            a.insert(a.end(), f[y].begin(), f[y].end());
        stable_sort(a.begin(), a.end());
        block x = {1, w[i], w[i]};
        int j = 0;
        while (j < (int)a.size() && a[j] < x)
        {
            x = join(x, a[j]);
            ++j;
        }
        f[i].push_back(x);
        f[i].insert(f[i].end(), a.begin() + j, a.end());
    }
    block ans = {0, 0, 0};
    for (auto x : f[1])
        ans = join(ans, x);
    cout << ans.v;
}
