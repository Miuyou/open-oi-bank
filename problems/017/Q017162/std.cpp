#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int f[N][2];
vector<int> d;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        if (m % i == 0)
            d.push_back(i);
    while (n--)
    {
        int a, c;
        cin >> a >> c;
        if (m % a)
            continue;
        for (int r : d)
            if (r % a == 0)
                f[r / a][c] = (f[r / a][c] + f[r][1 - c]) % mod;
        f[m / a][c] = (f[m / a][c] + 1) % mod;
    }
    cout << (f[1][0] + f[1][1]) % mod;
}
