#include <bits/stdc++.h>
using namespace std;
const int N = 6010, mod = 998244353;
long long t[N], f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> odd, even;
    for (int i = 1; i <= m; ++i)
    {
        int d;
        cin >> d;
        if (d % 2)
            odd.push_back(d);
        else
            even.push_back(d);
    }
    for (int a : even)
    {
        for (int b : odd)
        {
            if (a + b <= n)
                ++t[a + b];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i * t[i] % mod;
        for (int s = 1; s <= i; ++s)
            f[i] = (f[i] + t[s] * f[i - s]) % mod;
    }
    cout << f[n] << "\n";
}
