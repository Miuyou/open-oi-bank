#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int n;
int countways(int h)
{
    vector<int> f(h + 2), g(h + 2);
    f[0] = 1;
    for (int i = 1; i <= 2 * n; ++i)
    {
        g[0] = f[1];
        for (int j = 1; j <= h; ++j)
            g[j] = (f[j - 1] + f[j + 1]) % mod;
        swap(f, g);
    }
    return f[0];
}
int main()
{
    int h;
    cin >> n >> h;
    cout << (countways(h) - countways(h - 1) + mod) % mod;
}
