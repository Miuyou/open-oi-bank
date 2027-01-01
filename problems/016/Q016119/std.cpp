#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
const ll inf = 1LL << 60;
struct Val
{
    ll val = inf;
    int cnt = 0;
    void take(Val x)
    {
        if (x.val < val)
            val = x.val, cnt = x.cnt;
        else if (x.val == val)
            cnt = (cnt + x.cnt) % mod;
    }
};
vector<int> pos[N];
int a[N], b[N];
int main()
{
    int n, m, h = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        h = max(h, a[i]);
    }
    for (int i = 1; i <= m && i <= h; ++i)
    {
        for (int j = i; j <= h; j += i)
            pos[j].push_back(i);
    }
    vector<Val> f;
    for (int x : pos[a[1]])
        f.push_back({abs(x - b[1]), 1});
    for (int i = 2; i <= n; ++i)
    {
        vector<Val> g;
        Val best;
        int j = 0;
        for (int x : pos[a[i]])
        {
            while (j < (int)f.size() && pos[a[i - 1]][j] <= x - 2)
            {
                best.take(f[j]);
                ++j;
            }
            Val cur = best;
            if (cur.val != inf)
                cur.val += abs(x - b[i]);
            g.push_back(cur);
        }
        f.swap(g);
    }
    Val ans;
    for (Val x : f)
        ans.take(x);
    if (ans.val == inf)
        cout << "-1 0";
    else
        cout << ans.val << " " << ans.cnt;
}
