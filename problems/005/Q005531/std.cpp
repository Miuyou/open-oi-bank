#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int c[N], a[3];
bool dfs(int x, int k)
{
    c[x] = k;
    ++a[k];
    for (int y : v[x])
    {
        if (c[y] == k)
            return 0;
        if (!c[y] && !dfs(y, 3 - k))
            return 0;
    }
    return 1;
}

int main()
{
    cin >> n >> m;
    read();
    long long ans = 1LL * n * (n - 1) / 2 - m;
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            a[1] = a[2] = 0;
            if (!dfs(i, 1))
            {
                puts("0");
                return 0;
            }
            for (int j = 1; j <= 2; ++j)
                ans -= 1LL * a[j] * (a[j] - 1) / 2;
        }
    cout << ans;
}
