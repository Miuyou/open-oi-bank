#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
int g[N], vis[N];
int after(int x, int i)
{
    return g[max(0, i - 2)] ^ g[max(0, x - i - 1)];
}
int main()
{
    int n;
    string a;
    cin >> n >> a;
    for (int x = 1; x <= n; ++x)
    {
        for (int i = 1; i <= x; ++i)
        {
            int y = after(x, i);
            if (y <= x)
                vis[y] = x;
        }
        while (vis[g[x]] == x)
            ++g[x];
    }
    int s = 0;
    vector<pair<int, int>> v;
    for (int l = 0, r; l < n; l = r)
    {
        r = l + 1;
        while (r < n && a[r] == a[l])
            ++r;
        if (a[l] != '.')
        {
            s ^= g[r - l];
            v.push_back({l, r - l});
        }
    }
    int cnt = 0, id = 0;
    for (auto [l, x] : v)
        for (int i = 1; i <= x; ++i)
            if ((g[x] ^ after(x, i)) == s)
            {
                ++cnt;
                if (!id)
                    id = l + i;
            }
    cout << cnt << " " << id;
}
