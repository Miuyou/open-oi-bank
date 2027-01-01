#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

long long s[N], sum, ans;
int pos;
void dfs(int x, int fa)
{
    long long t = 0;
    for (int y : v[x])
        if (y != fa)
        {
            dfs(y, x);
            s[x] += s[y];
            t = max(t, s[y]);
        }
    t = max(t, sum - s[x]);
    if (t < ans || (t == ans && x < pos))
    {
        ans = t;
        pos = x;
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        sum += s[i];
    }
    read();
    ans = sum + 1;
    dfs(1, 0);
    cout << ans << " " << pos;
}
