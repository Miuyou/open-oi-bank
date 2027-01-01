#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int p[N];
long long f[N][2];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        f[i][x % 2] = 1;
    }
    for (int y = n; y > 1; --y)
    {
        int x = p[y];
        long long u = f[x][0], v = f[x][1], a = f[y][0], b = f[y][1];
        f[x][0] = (u * b + u * a + v * b) % mod;
        f[x][1] = (v * b + u * b + v * a) % mod;
    }
    cout << f[1][1];
}
