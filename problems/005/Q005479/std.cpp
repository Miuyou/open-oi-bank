#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

int a[N];
long long cnt, ans;
void dfs(int x, int p)
{
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            a[x] ^= a[y];
        }
}
void work(int x, int p, int h, int z)
{
    if (p)
    {
        if (a[x] == a[1])
        {
            ans += z - h;
            ++cnt;
            ++h;
        }
        if (!a[x])
            ++z;
    }
    for (int y : v[x])
        if (y != p)
            work(y, x, h, z);
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    work(1, 0, 0, 0);
    cout << ans + cnt * (cnt - 1) / 2;
}
