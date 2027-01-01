#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, c[N], w[N];
long long f[N];

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> w[i];
    for (int i = 2; i <= n; ++i)
    {
        f[i] = f[i - 1];
        if (c[i - 1] + c[i] == 7)
            f[i] = max(f[i], f[i - 2] + min(w[i - 1], w[i]));
    }
    cout << f[n] << '\n';
}
