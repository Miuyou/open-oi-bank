#include <bits/stdc++.h>
using namespace std;
int c[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        ++c[x % m];
    }
    int z = 0, mn = 0;
    long long sum = 0;
    for (int i = 0, x; i < m; ++i)
    {
        cin >> x;
        z += c[i] - x;
        mn = min(mn, z);
        sum += z;
    }
    cout << sum - 1LL * mn * m;
}
