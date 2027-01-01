#include <bits/stdc++.h>
using namespace std;
struct node
{
    long long best, cnt, all;
} f[20][2][2][2];
string a, b;
int n;
node dfs(int i, bool start, bool lo, bool hi)
{
    if (i == n)
        return {start, 1, 1};
    node &ans = f[i][start][lo][hi];
    if (ans.all)
        return ans;
    int l = lo ? a[i] - '0' : 0, r = hi ? b[i] - '0' : 9;
    for (int x = l; x <= r; ++x)
    {
        node t = dfs(i + 1, start || x, lo && x == l, hi && x == r);
        if (x)
            t.best *= x;
        else if (start)
            t.best = 0, t.cnt = t.all;
        ans.all += t.all;
        if (t.best > ans.best)
        {
            ans.best = t.best;
            ans.cnt = t.cnt;
        }
        else if (t.best == ans.best)
            ans.cnt += t.cnt;
    }
    return ans;
}
int main()
{
    cin >> a >> b;
    a = string(b.size() - a.size(), '0') + a;
    n = b.size();
    node ans = dfs(0, 0, 1, 1);
    cout << ans.best << " " << ans.cnt;
}
