#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
vector<int> v[N];
bool a[N];
bool decide(int x)
{
    for (int y : v[x])
    {
        if (a[y])
            return false;
    }
    return true;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    int ans = 0;
    for (int s = 0; s < (1 << k); ++s)
    {
        for (int i = 1; i <= k; ++i)
            a[i] = s >> (i - 1) & 1;
        for (int i = n; i > k; --i)
            a[i] = decide(i);
        bool ok = true;
        for (int i = 1; i <= k; ++i)
        {
            if (a[i] != decide(i))
                ok = false;
        }
        if (ok)
            ++ans;
    }
    cout << ans;
}
