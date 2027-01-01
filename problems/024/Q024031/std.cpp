#include <bits/stdc++.h>
using namespace std;
const int P = 998244353;
bool row[200010], col[200010];
long long power(long long x, long long y)
{
    long long ans = 1;
    while (y)
    {
        if (y & 1)
            ans = ans * x % P;
        x = x * x % P;
        y >>= 1;
    }
    return ans;
}
int main()
{
    int n, m;
    long long t;
    cin >> n >> m >> t;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        row[x] = col[y] = true;
    }
    int a = 0, b = 0, c = 0;
    for (int i = 1; i <= n; ++i)
    {
        a += !row[i];
        b += !col[i];
        c += !row[i] && !col[i];
    }
    long long v = power(n, P - 2);
    cout << power(1LL * a * b % P * v % P * v % P, t) << " " << power(c * v % P, t);
}
