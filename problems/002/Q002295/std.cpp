#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long h[N], f[N];
int main()
{
    int n, c, p;
    cin >> n >> c >> p;
    h[1] = -p;
    for (int i = 2; i <= n; ++i)
    {
        cin >> p;
        f[i] = max(f[i - 1], h[i - 1] + p - c);
        h[i] = max(h[i - 1], f[i - 2] - p);
    }
    cout << f[n];
}
