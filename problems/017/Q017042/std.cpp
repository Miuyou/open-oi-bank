#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int a[N];
long long f[N][N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    f[1][0] = abs(a[1]);
    for (int i = 1; i < n; ++i)
    {
        f[i + 1][i] = 1LL << 60;
        for (int j = 0; j < i; ++j)
        {
            f[i + 1][j] = f[i][j] + abs(a[i + 1] - a[i]) + c;
            f[i + 1][i] = min(f[i + 1][i], f[i][j] + abs(a[i + 1] - a[j]));
        }
    }
    cout << *min_element(f[n], f[n] + n);
}
