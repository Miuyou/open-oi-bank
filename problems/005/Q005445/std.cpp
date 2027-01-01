#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, f[18][N];
long long s[18][N];
int main()
{
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
        cin >> f[0][i] >> s[0][i];
    for (int i = 1; i < 18; ++i)
        for (int x = 1; x <= n; ++x)
        {
            int y = f[i - 1][x];
            f[i][x] = f[i - 1][y];
            s[i][x] = s[i - 1][x] + s[i - 1][y];
        }
    while (q--)
    {
        int x;
        long long b;
        cin >> x >> b;
        for (int i = 17; i >= 0; --i)
            if (f[i][x] && s[i][x] <= b)
            {
                b -= s[i][x];
                x = f[i][x];
            }
        cout << x << " " << b << "\n";
    }
}
