#include <bits/stdc++.h>
using namespace std;
using point = array<int, 3>;
const int N = 100010;
point a[N];
map<point, int> cnt;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        for (int &v : a[i])
            cin >> v;
        ++cnt[a[i]];
    }
    for (int i = 1; i <= n; ++i)
    {
        set<point> s;
        int same = 0;
        point p = {0, 1, 2};
        do
        {
            int t = 0;
            for (int x = 0; x < 3; ++x)
                for (int y = 0; y < x; ++y)
                    t += p[y] > p[x];
            for (int m = 0; m < 8; ++m)
            {
                if ((t + __builtin_popcount(m)) % 2)
                    continue;
                point z;
                for (int j = 0; j < 3; ++j)
                {
                    z[j] = a[i][p[j]];
                    if (m >> j & 1)
                        z[j] = -z[j];
                }
                if (z == a[i])
                    ++same;
                s.insert(z);
            }
        } while (next_permutation(p.begin(), p.end()));
        int ans = 0;
        for (auto z : s)
        {
            auto it = cnt.find(z);
            if (it != cnt.end())
                ans += it->second;
        }
        cout << ans << " " << same << "\n";
    }
}
