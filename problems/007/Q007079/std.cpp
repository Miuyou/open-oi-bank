#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N], f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        f[i] = max(f[i - 1], f[max(0, i - 3)] + a[i - 1]);
    }
    cout << f[n] << '\n';
}
