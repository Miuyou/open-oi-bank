#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, c;
        cin >> a >> b >> c;
        f[i] = f[i - 1] + a;
        if (i >= 2)
            f[i] = min(f[i], f[i - 2] + b);
        if (i >= 3)
            f[i] = min(f[i], f[i - 3] + c);
    }
    cout << f[n];
}
