#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

long long s[N], ans;
int c[N];
void dfs(int x, int p)
{
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            s[x] += s[y];
            c[x] += c[y];
        }
    if (!c[x])
        c[x] = 1;
    ans = max(ans, (s[x] + c[x] - 1) / c[x]);
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << ans;
}
