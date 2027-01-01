#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[20010];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0] = 1;
    while (n--)
    {
        int w, l, r;
        cin >> w >> l >> r;
        for (int j = min(m, r); j >= max(l, w); --j)
            f[j] = (f[j] + f[j - w]) % mod;
    }
    cout << f[m];
}
