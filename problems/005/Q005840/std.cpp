#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int c[N], a[210];
vector<int> f;
void add(int x)
{
    if (!c[x])
        f.push_back(x);
    ++c[x];
}
int main()
{
    int n, k, ans = 1;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int z = 0;
        for (int j = 1; j <= n; ++j)
        {
            int x = abs(a[i] - a[j]);
            if (!x)
            {
                ++z;
                continue;
            }
            for (int d = 1; d * d <= x; ++d)
                if (x % d == 0)
                {
                    add(d);
                    if (d * d != x)
                        add(x / d);
                }
        }
        if (z >= k)
        {
            cout << -1;
            return 0;
        }
        for (int d : f)
        {
            if (c[d] + z >= k)
                ans = max(ans, d);
            c[d] = 0;
        }
        f.clear();
    }
    cout << ans;
}
