#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
vector<int> v[N], big[N];
long long a[N], tag[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int b = sqrt(2 * m);
    for (int x = 1; x <= n; ++x)
        if ((int)v[x].size() > b)
            for (int y : v[x])
                big[y].push_back(x);
    while (q--)
    {
        int t, x;
        cin >> t >> x;
        if (t == 1)
        {
            int d;
            cin >> d;
            if ((int)v[x].size() > b)
                tag[x] += d;
            else
                for (int y : v[x])
                    a[y] += d;
        }
        else
        {
            long long ans = a[x];
            for (int y : big[x])
                ans += tag[y];
            cout << ans << '\n';
        }
    }
}
