#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n * m);
    for (int &x : a)
        cin >> x;
    vector<array<int, 2>> c(n);
    long long f = 0, g = 0;
    for (int i = n - 1; i >= 0; --i)
    {
        long long u = inf, v = inf;
        int x = 0, y = 0;
        for (int j = 1; j <= m; ++j)
        {
            long long t = a[i * m + j - 1] + (i + 1 < n && c[i + 1][0] == j ? g : f);
            if (t < u)
            {
                v = u;
                y = x;
                u = t;
                x = j;
            }
            else if (t < v)
            {
                v = t;
                y = j;
            }
        }
        c[i] = {x, y};
        f = u;
        g = v;
    }
    cout << f << "\n";
    int last = 0;
    for (int i = 0; i < n; ++i)
    {
        last = c[i][c[i][0] == last];
        cout << last << (i + 1 == n ? '\n' : ' ');
    }
}
