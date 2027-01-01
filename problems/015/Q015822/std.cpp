#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> a;
    for (int v = 2; v <= 9; ++v)
    {
        for (int l = 2; l < (1 << v); l += 2)
        {
            int len = __builtin_popcount(l);
            if (len + 2 > n)
                continue;
            int x = 0;
            for (int j = 1; j < v; ++j)
                if (l >> j & 1)
                    x = x * 10 + j;
            x = x * 10 + v;
            for (int r = 1; r < (1 << v); ++r)
            {
                if (len + 1 + __builtin_popcount(r) != n)
                    continue;
                int y = x;
                for (int j = v - 1; j >= 0; --j)
                    if (r >> j & 1)
                        y = y * 10 + j;
                a.push_back(y);
            }
        }
    }
    sort(a.begin(), a.end());
    cout << (k > (int)a.size() ? -1 : a[k - 1]);
}
