#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 1000000007;
int l[N], r[N], f[N];
int main()
{
    int n;
    cin >> n;
    l[1] = r[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        l[i] = l[a];
        r[i] = 1 - l[b];
        f[i] = (f[a] + f[b] + (r[a] == r[b])) % mod;
    }
    cout << f[n];
}
