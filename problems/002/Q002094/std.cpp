#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], b[N], c[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &c[i]);
    long long x = 0, y = 0, p = 1;
    for (int i = 1; i <= n; ++i)
    {
        x = (x * b[i] + a[i]) % mod;
        y = (y * b[i] + c[i]) % mod;
        p = p * b[i] % mod;
    }
    if (lexicographical_compare(c + 1, c + n + 1, a + 1, a + n + 1))
        y += p;
    cout << (y - x + mod) % mod;
}
