#include <bits/stdc++.h>
using namespace std;
int g[5010], vis[5010];
int main()
{
    int n;
    string a;
    cin >> n >> a;
    for (int k = 2; k <= n; ++k)
    {
        for (int i = 1; i < k; ++i)
        {
            int x = g[i - 1] ^ g[k - i - 1];
            if (x < k)
                vis[x] = k;
        }
        while (vis[g[k]] == k)
            ++g[k];
    }
    int start = -1;
    for (int i = 0; i < n; ++i)
        if (a[i] == a[(i + 1) % n])
            start = (i + 1) % n;
    if (start < 0)
    {
        if (g[n - 2])
            cout << "0 0";
        else
            cout << n << " 1";
        return 0;
    }
    a += a;
    int s = 0;
    vector<pair<int, int>> v;
    for (int l = start, r; l < start + n; l = r)
    {
        r = l + 1;
        while (r < start + n && a[r] != a[r - 1])
            ++r;
        v.push_back({l, r - l});
        s ^= g[r - l];
    }
    int cnt = 0, id = n + 1;
    for (auto [l, k] : v)
        for (int i = 1; i < k; ++i)
            if ((g[k] ^ g[i - 1] ^ g[k - i - 1]) == s)
            {
                ++cnt;
                id = min(id, (l + i - 1) % n + 1);
            }
    cout << cnt << " " << (cnt ? id : 0);
}
