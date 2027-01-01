#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

int d[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        d[x]++;
        d[y]++;
    }
    long long t = 0;
    for (int i = 1; i <= n; ++i)
        t += 1LL * d[i] * (n - 1 - d[i]);
    cout << 1LL * n * (n - 1) * (n - 2) / 6 - t / 2;
}
