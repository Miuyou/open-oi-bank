#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    string s;
    cin >> k >> s;
    int n = 1 << k;
    cout << k * (k + 1) / 2 << '\n';
    for (int r = 1; r <= k; ++r)
    {
        for (int d = r - 1; d >= 0; --d)
        {
            cout << r << ' ' << d;
            int step = 1 << d;
            for (int i = 0; i < n; ++i)
            {
                if (i & step)
                    continue;
                int block = i >> r;
                bool down = (block % 2) != (s[r - 1] - '0');
                int u = i, v = i + step;
                if (down)
                    swap(u, v);
                cout << ' ' << u << ' ' << v;
            }
            cout << '\n';
        }
    }
}
